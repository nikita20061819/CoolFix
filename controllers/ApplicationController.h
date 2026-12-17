#pragma once

#include <drogon/HttpController.h>

using namespace drogon;

class ApplicationController : public drogon::HttpController<ApplicationController>
{
  public:
    METHOD_LIST_BEGIN
      
      ADD_METHOD_TO(ApplicationController::getPage, "/application", Get);
  
      ADD_METHOD_TO(ApplicationController::submit, "/submit_application", Post);
    METHOD_LIST_END

    void getPage(const HttpRequestPtr &req,
                 std::function<void (const HttpResponsePtr &)> &&callback) const;

    void submit(const HttpRequestPtr &req,
                std::function<void (const HttpResponsePtr &)> &&callback) const;
};