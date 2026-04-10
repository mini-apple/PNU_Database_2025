#include "repository.hpp"

// Main Controller
int main() {
    Logger::info("Application Starting..."); // [로그] 시작

    crow::SimpleApp app;
    SCMRepository repo;

    // [Route 1] 대시보드
    CROW_ROUTE(app, "/")([&repo](const crow::request& req) {
        try {
            string type = req.url_params.get("type") ? req.url_params.get("type") : "";
            string keyword = req.url_params.get("keyword") ? req.url_params.get("keyword") : "";

            auto projects = repo.getDashboardList(type, keyword);
            crow::mustache::context ctx;
            ctx["keyword"] = keyword;
            for(size_t i=0; i<projects.size(); i++) {
                ctx["projects"][i]["id"] = projects[i].id;
                ctx["projects"][i]["ship_name"] = projects[i].ship_name;
                ctx["projects"][i]["ship_type"] = projects[i].ship_type;
                ctx["projects"][i]["contract_date"] = projects[i].contract_date;
                ctx["projects"][i]["delivery_date"] = projects[i].delivery_date;
                ctx["projects"][i]["status"] = projects[i].status;
            }
            return crow::response(crow::mustache::load("dashboard.html").render(ctx));
        } catch (exception& e) {
            Logger::error(string("Dashboard Error: ") + e.what()); // [로그] 에러
            return crow::response(500, e.what());
        }
    });

    // [Route 2] 프로젝트 상세
    CROW_ROUTE(app, "/project/<int>")([&repo](int pid) {
        try {
            auto d = repo.getProjectDetail(pid);
            crow::mustache::context ctx;
            ctx["id"] = d.id; ctx["ship_name"] = d.ship_name; ctx["ship_type"] = d.ship_type;
            ctx["contract_date"] = d.contract_date; ctx["delivery_date"] = d.delivery_date; ctx["status"] = d.status;
            ctx["total_cost"] = d.total_cost; ctx["total_carbon"] = d.total_carbon;
            ctx["transport_carbon"] = d.transport_carbon; ctx["storage_carbon"] = d.storage_carbon; ctx["carbon_intensity"] = d.carbon_intensity;
            for(size_t i=0; i<d.top_suppliers.size(); i++) {
                ctx["top_suppliers"][i]["rank"] = d.top_suppliers[i].rank;
                ctx["top_suppliers"][i]["name"] = d.top_suppliers[i].name;
                ctx["top_suppliers"][i]["amount"] = d.top_suppliers[i].amount;
            }
            return crow::response(crow::mustache::load("project_detail.html").render(ctx));
        } catch (exception& e) {
            Logger::error(string("Project Detail Error: ") + e.what());
            return crow::response("<script>alert('Error: " + string(e.what()) + "'); history.back();</script>");
        }
    });

    // [Route 3] 공급업체 리포트
    CROW_ROUTE(app, "/suppliers")([&repo](const crow::request& req) {
        try {
            vector<string> esg; string min="0", max="100"; bool search=false;
            
            // URL 파싱
            string url = req.raw_url; size_t q = url.find('?');
            if(q != string::npos) {
                stringstream ss(url.substr(q+1)); string seg;
                while(getline(ss, seg, '&')) {
                    size_t eq = seg.find('=');
                    if(eq != string::npos) {
                        string k = seg.substr(0, eq), v = seg.substr(eq+1);
                        if(k=="esg") esg.push_back(v);
                        else if(k=="min_rate") { min=v; search=true; }
                        else if(k=="max_rate") max=v;
                    }
                }
            }
            if(!search) { esg = {"A","B","C","D"}; min="0"; max="100"; }

            auto list = repo.getSupplierReport(esg, min, max);
            crow::mustache::context ctx;
            for(const auto& e : esg) {
                if(e=="A") ctx["check_A"]=true; if(e=="B") ctx["check_B"]=true;
                if(e=="C") ctx["check_C"]=true; if(e=="D") ctx["check_D"]=true;
            }
            ctx["min_rate"] = min; ctx["max_rate"] = max;
            for(size_t i=0; i<list.size(); i++) {
                ctx["suppliers"][i]["id"] = list[i].id; ctx["suppliers"][i]["name"] = list[i].name;
                ctx["suppliers"][i]["country"] = list[i].country; ctx["suppliers"][i]["esg_rating"] = list[i].esg_rating;
                ctx["suppliers"][i]["total_amount"] = list[i].total_amount; ctx["suppliers"][i]["delay_rate"] = list[i].delay_rate;
                ctx["suppliers"][i]["delayed_cnt"] = list[i].delayed_cnt; ctx["suppliers"][i]["total_delivery"] = list[i].total_delivery;
                ctx["suppliers"][i]["delay_color_class"] = list[i].delay_color_class;
            }
            return crow::response(crow::mustache::load("suppliers.html").render(ctx));
        } catch (exception& e) {
            Logger::error(string("Supplier Report Error: ") + e.what());
            return crow::response(500, e.what());
        }
    });

    // [Route 3-1] 공급업체 상세
    CROW_ROUTE(app, "/supplier/<int>")([&repo](const crow::request& req, int sid) {
        try {
            int page = req.url_params.get("page") ? stoi(req.url_params.get("page")) : 1;
            auto d = repo.getSupplierDetail(sid, page);
            crow::mustache::context ctx;
            ctx["id"]=d.id; ctx["name"]=d.name; ctx["country"]=d.country; ctx["esg_rating"]=d.esg_rating;
            ctx["manager"]=d.manager; ctx["contact"]=d.contact; ctx["current_page"]=d.current_page;
            if(d.has_prev){ ctx["has_prev"]=true; ctx["prev_page"]=d.prev_page; }
            if(d.has_next){ ctx["has_next"]=true; ctx["next_page"]=d.next_page; }
            for(size_t i=0; i<d.orders.size(); i++) {
                ctx["orders"][i]["po_id"]=d.orders[i].po_id; ctx["orders"][i]["order_date"]=d.orders[i].order_date;
                ctx["orders"][i]["status"]=d.orders[i].status; ctx["orders"][i]["delay_yn"]=d.orders[i].delay_yn;
            }
            return crow::response(crow::mustache::load("supplier_detail.html").render(ctx));
        } catch (exception& e) {
            Logger::error(string("Supplier Detail Error: ") + e.what());
            return crow::response(500, e.what());
        }
    });

    // [Route 4] 발주 화면
    CROW_ROUTE(app, "/order")([&repo]() {
        try {
            crow::mustache::context ctx;
            repo.getOrderFormData(ctx);
            return crow::response(crow::mustache::load("order.html").render(ctx));
        } catch (exception& e) {
            Logger::error(string("Order Form Error: ") + e.what());
            return crow::response(500, e.what());
        }
    });

    // [Route 5] 발주 트랜잭션
    CROW_ROUTE(app, "/api/order").methods(crow::HTTPMethod::POST)([&repo](const crow::request& req) {
        auto x = crow::json::load(req.body);
        if(!x) return crow::response(400, "Invalid JSON");
        try {
            string msg = repo.processOrderTransaction(x["project_id"].i(), x["supplier_id"].i(), x["warehouse_id"].i(), x["items"]);
            return crow::response(200, msg);
        } catch (exception& e) {
            Logger::error(string("Transaction Failed: ") + e.what());
            return crow::response(500, string("Transaction Failed: ") + e.what());
        }
    });

    app.port(18080).multithreaded().run();
    Logger::info("Application Stopped"); // [로그] 종료
}