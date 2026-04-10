#pragma once
#include "crow_all.h"
#include <string>
#include <vector>
#include <iostream>
#include <fstream>
#include <ctime>

using namespace std;

// [기능 4] 로그 시스템 (Logger)
class Logger {
public:
    static void info(const string& msg) {
        log("INFO", msg);
    }

    static void error(const string& msg) {
        cerr << "[ERROR] " << getCurrentTime() << " : " << msg << endl;
    }

    static void warning(const string& msg) {
        log("WARNING", msg);
    }

private:
    static void log(const string& level, const string& msg) {
        cout << "[" << level << "] " << getCurrentTime() << " : " << msg << endl;
    }

    static string getCurrentTime() {
        time_t now = time(0);
        struct tm tstruct;
        char buf[80];
        tstruct = *localtime(&now);
        strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", &tstruct);
        return string(buf);
    }
};

// [기능 4] 환경 설정 (AppConfig) - JSON 파일 로드
struct DBConfig {
    string host, port, dbname, user, password;
};

class AppConfig {
public:
    static DBConfig getDBConfig() {
        DBConfig config;
        try {
            ifstream i("config.json"); // 실행 파일 위치에 있어야 함
            if (!i.is_open()) {
                // 파일이 없으면 기본값 (또는 에러 처리)
                Logger::warning("config.json not found. Using default values.");
                return {"localhost", "5432", "scm_db", "scm_user", "0000"};
            }
            
            // crow::json을 사용하여 파싱 (간단하게 문자열로 읽어서 파싱)
            string str((istreambuf_iterator<char>(i)), istreambuf_iterator<char>());
            auto x = crow::json::load(str);
            
            if (!x) throw runtime_error("Invalid config.json format");

            config.host = x["db_host"].s();
            config.port = to_string(x["db_port"].i()); // 숫자로 올 수 있으므로
            config.dbname = x["db_name"].s();
            config.user = x["db_user"].s();
            config.password = x["db_password"].s();

        } catch (exception& e) {
            Logger::error("Config Load Failed: " + string(e.what()));
            throw;
        }
        return config;
    }

    static string getConnectionString() {
        DBConfig c = getDBConfig();
        return "host=" + c.host + " port=" + c.port + " dbname=" + c.dbname + " user=" + c.user + " password=" + c.password;
    }
};

// DTOs (데이터 전송 객체)
struct ProjectDTO {
    string id, ship_name, ship_type, contract_date, delivery_date, status;
};

struct SupplierRankDTO {
    string rank, name, amount;
};

struct ProjectDetailDTO {
    string id, ship_name, ship_type, contract_date, delivery_date, status;
    string total_cost;
    vector<SupplierRankDTO> top_suppliers;
    string total_carbon, transport_carbon, storage_carbon, carbon_intensity;
};

struct SupplierDTO {
    string id, name, country, esg_rating, total_amount;
    string delay_rate, delayed_cnt, total_delivery, delay_color_class;
};

struct SupplierPODTO {
    string po_id, order_date, status, delay_yn;
};

struct SupplierDetailDTO {
    string id, name, country, esg_rating, manager, contact;
    vector<SupplierPODTO> orders;
    bool has_prev, has_next;
    int current_page, prev_page, next_page;
};