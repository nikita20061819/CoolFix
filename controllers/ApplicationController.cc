#include "ApplicationController.h"
#include <fstream>
#include <mutex>
#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <algorithm>
#include <cctype>

namespace {

    
    std::mutex g_fileMutex;

    constexpr const char *kFilePath = "applications.txt";


    std::string sanitize(const std::string &s) {
        std::string out;
        out.reserve(s.size());
        for (char c : s) {
            unsigned char uc = static_cast<unsigned char>(c);
            if (uc == '\r' || uc == '\n' || uc == '\t') {
                out += ' ';
            } else if (uc >= 32 || uc >= 128) {
                out += c;
            }
        }
        auto notSpace = [](unsigned char ch) { return !std::isspace(ch); };
        out.erase(out.begin(), std::find_if(out.begin(), out.end(), notSpace));
        out.erase(std::find_if(out.rbegin(), out.rend(), notSpace).base(), out.end());
        return out;
    }

    std::string currentTimestamp() {
        auto now = std::chrono::system_clock::now();
        std::time_t t = std::chrono::system_clock::to_time_t(now);
        std::tm tm{};
#ifdef _WIN32
        localtime_s(&tm, &t);
#else
        localtime_r(&t, &tm);
#endif
        std::ostringstream oss;
        oss << std::put_time(&tm, "%Y-%m-%d %H:%M:%S");
        return oss.str();
    }
}

void ApplicationController::getPage(const HttpRequestPtr &req,
                                    std::function<void (const HttpResponsePtr &)> &&callback) const
{
    auto resp = drogon::HttpResponse::newHttpViewResponse("application");
    callback(resp);
}

void ApplicationController::submit(const HttpRequestPtr &req,
                                   std::function<void (const HttpResponsePtr &)> &&callback) const
{
    
    auto params = req->getParameters();

    auto get = [&](const std::string &k) -> std::string {
        auto it = params.find(k);
        return it == params.end() ? std::string() : it->second;
    };

    std::string service = sanitize(get("service"));
    std::string brand   = sanitize(get("brand"));
    std::string name    = sanitize(get("name"));
    std::string phone   = sanitize(get("phone"));
    std::string vk      = sanitize(get("vk"));
    std::string message = sanitize(get("message"));
    std::string consent = sanitize(get("consent"));

    // Серверная валидация (не полагаемся только на HTML required)
    const bool hasContact = !phone.empty() || !vk.empty();
    if (service.empty() || brand.empty() || name.empty() ||
        message.empty() || consent.empty() || !hasContact)
    {
        auto resp = HttpResponse::newRedirectionResponse("/application?error=1");
        callback(resp);
        return;
    }

    
    {
        std::lock_guard<std::mutex> lock(g_fileMutex);
        std::ofstream f(kFilePath, std::ios::app);
        if (f.is_open()) {
            f << "========================================\n";
            f << "Дата:     " << currentTimestamp() << "\n";
            f << "Услуга:   " << service << "\n";
            f << "Марка:    " << brand << "\n";
            f << "Имя:      " << name << "\n";
            f << "Телефон:  " << (phone.empty() ? "—" : phone) << "\n";
            f << "ВК:       " << (vk.empty()    ? "—" : vk)    << "\n";
            f << "Проблема: " << message << "\n";
            f << "----------------------------------------\n\n";
            f.flush();
        } else {
            LOG_ERROR << "Не удалось открыть файл заявок: " << kFilePath;
        }
    }

    
    auto resp = HttpResponse::newRedirectionResponse("/?success=1");
    callback(resp);
}