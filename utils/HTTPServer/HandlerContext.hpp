#pragma once

#include <datetime.h>
#include <httplib.h>
#include <nlohmann/json.hpp>
#include <optional>
#include <map>
#include <memory>

namespace Utils::HTTPServer {

    using std::map;
    using std::optional;
    using std::nullopt;
    using std::shared_ptr;
    using std::string;
    using jed_utils::datetime;
    using nlohmann::json;
    using httplib::Request;
    using httplib::Response;

    struct HandlerContext {
        int handle_id;
        const Request& request;
        Response& response;
        optional<json> json_body;
        map<string, long long> ll_params = {};
        map<string, double> double_params = {};
        map<string, string> string_params = {};
        map<string, bool> bool_params = {};
        map<string, datetime> datetime_params = {};
    };
}