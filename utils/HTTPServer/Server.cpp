#include <utils/HTTPServer/Server.hpp>
#include <utils/Random/Random.hpp>
#include <utils/Logger/InterfaceLogger.hpp>
#include <utils/Datetime.hpp>
#include <utils/JSONKeys.hpp>
#include <fmt/format.h>
#include <stdexcept>

namespace Utils::HTTPServer {
    using std::chrono::high_resolution_clock;
    using std::chrono::milliseconds;
    using std::make_shared;
    using std::pair;
    using std::invalid_argument;
    using std::runtime_error;
    using std::exception;
    using Utils::Datetime::DATETIME_FORMAT;
    using Utils::Random::rand_int;
    using Utils::Logger::logger;
    using Utils::JSONKeys::HANDLE_ID_KEY;
    using Utils::JSONKeys::STATUS_KEY;
    using Utils::JSONKeys::RESULT_KEY;
    using ptrIHandler = shared_ptr<InterfaceHandler>;

    Server::Server(string_view ip, int port, string_view auth_key):
        _ip(ip),
        _port(port),
        _auth_key(auth_key)
    {};
        
    void Server::add_handler(ptrIHandler handler) noexcept {
        _handlers.push_back(handler);
    };

    void Server::add_handlers(const vector<ptrIHandler>& handlers) noexcept {
        for (ptrIHandler handler : handlers) {
            _handlers.push_back(handler);
        }
    };

    void Server::stop() {
        _server.stop();
    };

    void Server::run() {
        const string auth_key = _auth_key;
        for (ptrIHandler handler : _handlers) {
            const httplib::Server::Handler http_handler =
            [handler, &auth_key](const Request& request, Response& response) {
                const auto start = high_resolution_clock::now();
                int handle_id = rand_int(1, 1000000);
                #ifndef NDEBUG
                logger->debug("SERVER::REQUEST", fmt::format(
                    "({}) {}",
                    handle_id,
                    request.body
                ), __FILE__, __LINE__);
                #endif
                json handle_result;
                auto handler_context = make_shared<HandlerContext>(HandlerContext{
                    .handle_id = handle_id,
                    .request = request,
                    .response = response,
                    .json_body = json::accept(request.body)
                        ? optional<json>(json::parse(request.body))
                        : nullopt
                });
                try {
                    response.status = 200;

                    const HandlerSignature& signature = handler->get_signature();
                    if (signature.is_auth) {
                        if (const auto authorize_header = request.headers.find("Authorization");
                            authorize_header == request.headers.end() || authorize_header->second != auth_key) {
                            throw string("UNAUTHORIZED");
                        }
                    }
                    vector<pair<bool, const Param&>> path_and_query_params;
                    for (const Param& path_param : signature.path_params) {
                        path_and_query_params.push_back({
                            true,
                            path_param
                        });
                    }
                    for (const Param& query_param : signature.query_params) {
                        path_and_query_params.push_back({
                            false,
                            query_param
                        });
                    }
                    for (const auto& [is_path_param, param] : path_and_query_params) {
                        const auto& [name, type, is_required, min, max] = param;
                        bool contains = (
                            is_path_param
                            ? request.path_params.find(name) != request.path_params.end()
                            : request.params.find(name) != request.params.end()
                        );
                        if (!is_required && !contains) {
                            continue;
                        }
                        const string& value = (
                            is_path_param
                            ? request.path_params.at(name)
                            : request.params.find(name)->second
                        );
                        if (type == ParamType::STRING) {
                            handler_context->string_params[name] = value;
                            if (min.has_value() && static_cast<long long>(value.size()) < *min) {
                                throw invalid_argument(fmt::format(
                                    "invalid {}. size of param {} must be greater than {}",
                                    (is_path_param ? "path"  : "param"),
                                    name,
                                    *min
                                ));
                            }
                            if (max.has_value() && static_cast<long long>(value.size()) < *max) {
                                throw invalid_argument(fmt::format(
                                    "invalid {}. size of param {} must be less than {}",
                                    (is_path_param ? "path"  : "param"),
                                    name,
                                    *max
                                ));
                            }
                        } else if (type == ParamType::INT) {
                            try {
                                handler_context->ll_params[name] = stoll(value);
                            } catch (const exception&) {
                                throw invalid_argument(fmt::format(
                                    "invalid {}. param {} must be integer",
                                    (is_path_param ? "path"  : "param"),
                                    name
                                ));
                            }
                            if (min.has_value() && handler_context->ll_params[name] < *min) {
                                throw invalid_argument(fmt::format(
                                    "invalid {}. param {} must be greater than {}",
                                    (is_path_param ? "path"  : "param"),
                                    name,
                                    *min
                                ));
                            }
                            if (max.has_value() && handler_context->ll_params[name] > *max) {
                                throw invalid_argument(fmt::format(
                                    "invalid {}. param {} must be less than {}",
                                    (is_path_param ? "path"  : "param"),
                                    name,
                                    *max
                                ));
                            }
                        } else if (type == ParamType::FLOAT) {
                            try {
                                handler_context->double_params[name] = stod(value);
                            } catch (const exception&) {
                                throw invalid_argument(fmt::format(
                                    "invalid {}. param {} must be float",
                                    (is_path_param ? "path"  : "param"),
                                    name
                                ));
                            }
                            if (min.has_value() && static_cast<long long>(handler_context->double_params[name]) < *min) {
                                throw invalid_argument(fmt::format(
                                    "invalid {}. param {} must be greater than {}",
                                    (is_path_param ? "path"  : "param"),
                                    name,
                                    *min
                                ));
                            }
                            if (max.has_value() && static_cast<long long>(handler_context->double_params[name]) > *max) {
                                throw invalid_argument(fmt::format(
                                    "invalid {}. param {} must be less than {}",
                                    (is_path_param ? "path"  : "param"),
                                    name,
                                    *max
                                ));
                            }
                        } else if (type == ParamType::BOOL) {
                            if (value != "true" && value != "false") {
                                throw invalid_argument(fmt::format(
                                    "invalid {}. param {} must be boolean",
                                    (is_path_param ? "path"  : "param"),
                                    name
                                ));
                            }
                            handler_context->bool_params[name] = value == "true";
                        } else if (type == ParamType::DATETIME) {
                            try {
                                handler_context->datetime_params[name] = datetime::parse(DATETIME_FORMAT, value);
                            } catch (const exception&) {
                                throw invalid_argument(fmt::format(
                                    "invalid {} param must be datetime",
                                    (is_path_param ? "path" : "param"),
                                    name
                                ));
                            }
                        } 
                    }

                    if (signature.is_json_body && !json::accept(request.body)) {
                        throw invalid_argument("body must be json");
                    }

                    if (signature.is_json_body && !signature.body_params.empty()) {
                        json body_json = json::parse(request.body);
                        if (!body_json.is_object()) {
                            throw invalid_argument("body must be object");                            
                        }
                        for (const auto&[name, type, is_required, min, max] : signature.body_params) {
                            if (body_json.find(name) == body_json.end() && is_required) {
                                throw invalid_argument(fmt::format("body must have key {}", name));
                            }
                            if (body_json.find(name) == body_json.end()) {
                                continue;
                            }
                            json body_json_param = body_json[name];
                            if (type == ParamType::INT) {
                                if (!body_json_param.is_number_integer()) {
                                    throw invalid_argument(fmt::format(
                                        "body param {} must be integer",
                                        name
                                    ));
                                }
                                if (min.has_value() && body_json_param.get<long long>() < *min) {
                                    throw invalid_argument(fmt::format(
                                        "body param {} must be greater than {}",
                                        name,
                                        *min
                                    ));
                                }
                                if (max.has_value() && body_json_param.get<long long>() > *max) {
                                    throw invalid_argument(fmt::format(
                                        "body param {} must be less than {}",
                                        name,
                                        *max
                                    ));
                                }
                            }
                            if (type == ParamType::FLOAT) {
                                if (!body_json_param.is_number_float()) {
                                    throw invalid_argument(fmt::format(
                                        "body param {} must be float",
                                        name
                                    ));
                                }
                                if (min.has_value() && static_cast<long long>(body_json_param.get<double>()) < *min) {
                                    throw invalid_argument(fmt::format(
                                        "body param {} must be greater than {}",
                                        name,
                                        *min
                                    ));
                                }
                                if (max.has_value() && static_cast<long long>(body_json_param.get<double>()) > *max) {
                                    throw invalid_argument(fmt::format(
                                        "body param {} must be less than {}",
                                        name,
                                        *max
                                    ));
                                }
                            }
                            if (type == ParamType::STRING) {
                                if (!body_json_param.is_string()) {
                                    throw invalid_argument(fmt::format(
                                        "body param {} must be string",
                                        name
                                    ));
                                }
                                if (min.has_value() && static_cast<long long>(body_json_param.get<string>().size()) < *min) {
                                    throw invalid_argument(fmt::format(
                                        "body param {} size must be greater than {}",
                                        name,
                                        *min
                                    ));
                                }
                                if (max.has_value() && static_cast<long long>(body_json_param.get<string>().size()) > *max) {
                                    throw invalid_argument(fmt::format(
                                        "body param {} size must be greater than {}",
                                        name,
                                        *max
                                    ));
                                }
                            }
                            if (type == ParamType::BOOL && !body_json_param.is_boolean()) {
                                throw invalid_argument(fmt::format("body param {} must be boolean", name));
                            }
                            if (type == ParamType::ARRAY) {
                                if (!body_json_param.is_array()) {
                                    throw invalid_argument(fmt::format("body param {} must be array", name));
                                }
                                if (min.has_value() && static_cast<long long>(body_json_param.size()) < *min) {
                                    throw invalid_argument(fmt::format(
                                        "body param {} size must be greater than {}",
                                        name,
                                        *min
                                    ));
                                }
                                if (max.has_value() && static_cast<long long>(body_json_param.size()) > *max) {
                                    throw invalid_argument(fmt::format(
                                        "body param {} size must be less than {}",
                                        name,
                                        *max
                                    ));
                                }
                            }
                            if (type == ParamType::OBJECT && !body_json_param.is_object()) {
                                throw invalid_argument(fmt::format("body param {} must be object", name));
                            }
                            if (type == ParamType::DATETIME) {
                                if (!body_json_param.is_string()) {
                                    throw invalid_argument(fmt::format("body param {} must be datetime", name));
                                }
                                try {
                                    datetime::parse(DATETIME_FORMAT, body_json_param);
                                } catch (const runtime_error&) {
                                    throw invalid_argument(fmt::format("body param {} must be datetime", name));
                                }
                            }
                        }
                    }

                    handle_result = handler->handle(handler_context);
                    const auto end = high_resolution_clock::now();
                    const long long duration = duration_cast<milliseconds>(end - start).count();
                    string full_path = request.path + "?";
                    for (const auto& [key, value] : request.params) {
                        full_path += fmt::format("{}={}&", key, value);
                    }

                    logger->info("SERVER::REQUEST", fmt::format(
                        "({}/{}) ({}/{}ms) {} {}",
                        handler->get_signature().name,
                        request.method,
                        response.status,
                        duration,
                        handle_id,
                        full_path
                    ), __FILE__, __LINE__);
                } catch (const string&) {
                    response.status = 401;
                    handle_result = "unauthorized";
                } catch (const invalid_argument& exc) {
                    response.status = 400;
                    handle_result = fmt::format("invalid_argument: {}", exc.what());
                } catch (const runtime_error& exc) {
                    response.status = 409;
                    handle_result = fmt::format("runtime_error: {}", exc.what());
                } catch (const exception& exc) {
                    response.status = 500;
                    handle_result = fmt::format("unexpected_exception: {}", exc.what());
                    logger->error("SERVER::HANDLE", fmt::format(
                        "({}) {}",
                        handle_id,
                        exc.what()
                    ), __FILE__, __LINE__);
                } catch (...) {
                    response.status = 500;
                    handle_result = "unexpected_exception";
                    logger->error("SERVER::HANDLE", fmt::format(
                        "({})",
                        handle_id
                    ), __FILE__, __LINE__);
                }
                response.set_content(
                    json{
                        {HANDLE_ID_KEY, handle_id},
                        {STATUS_KEY, response.status}, 
                        {RESULT_KEY, handle_result},
                    }.dump(), 
                    "application/json"
                );

                #ifndef NDEBUG
                logger->debug("SERVER::RESPONSE", fmt::format(
                        "({}) {}",
                        handle_id,
                        response.body
                    ), __FILE__, __LINE__);
                #endif
            };

            const HandlerSignature& signature = handler->get_signature();
            string method;
            switch (signature.method) {
                case RequestHandlerMethod::GET:
                    _server.Get(signature.pattern, http_handler);
                    method = "GET";
                    break;
                case RequestHandlerMethod::POST:
                    _server.Post(signature.pattern, http_handler);
                    method = "POST";
                    break;
                case RequestHandlerMethod::PATCH:
                    _server.Patch(signature.pattern, http_handler);
                    method = "PATCH";
                    break;
                case RequestHandlerMethod::DELETE:
                    _server.Delete(signature.pattern, http_handler);
                    method = "DELETE";
                    break;
                case RequestHandlerMethod::NONE:
                    method = "NONE";
                    break;
            }
            logger->info(
                "SERVER::SET_HANDLER", fmt::format(
                    "handler={} method={} pattern={}",
                    signature.name,
                    method,
                    signature.pattern,
                    signature.is_auth
                ),
                __FILE__,
                __LINE__
            );
        }
        logger->info(
            "SERVER::LISTEN", 
            fmt::format("{}:{}", _ip, _port), 
            __FILE__, 
            __LINE__
        );
        _server.listen(_ip, _port);
    }
};