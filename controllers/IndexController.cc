#include "IndexController.h"

void IndexController::asyncHandleHttpRequest(const HttpRequestPtr& req,
                                             std::function<void (const HttpResponsePtr &)> &&callback)
{
    

    auto resp = drogon::HttpResponse::newHttpViewResponse("home");
    callback(resp);
}