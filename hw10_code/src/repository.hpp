#pragma once
#include "common.h"
#include <libpq-fe.h>
#include <sstream>

// DB Connection Manager (RAII)
class DBConnection {
private:
    PGconn* conn;

public:
    DBConnection() {
        // [로그] DB 접속 시도
        string connStr = AppConfig::getConnectionString();
        conn = PQconnectdb(connStr.c_str());
        if (PQstatus(conn) != CONNECTION_OK) {
            string err = PQerrorMessage(conn);
            PQfinish(conn);
            Logger::error("DB Connection Failed: " + err); // [로그] 실패
            throw runtime_error("DB Connection Failed");   // [예외 처리]
        }
        Logger::info("DB Connected Successfully"); // 매번 로그를 남김
    }

    ~DBConnection() {
        if (conn) PQfinish(conn);
    }

    PGresult* exec(const string& sql) {
        return PQexec(conn, sql.c_str());
    }

    PGconn* get() const { return conn; }
};

// Repository (Business Logic)
class SCMRepository {
public:
    // [기능 1] 대시보드
    vector<ProjectDTO> getDashboardList(string type, string keyword) {
        DBConnection db;
        vector<ProjectDTO> projects;
        string sql = "SELECT ProjectID, ShipName, ShipType, TO_CHAR(ContractDate, 'YYYY-MM-DD'), TO_CHAR(DeliveryDueDate, 'YYYY-MM-DD'), Status FROM ShipProject ";

        if (!keyword.empty()) {
            if (type == "id") {
                if (keyword.find_first_not_of("0123456789") == string::npos) sql += "WHERE ProjectID = " + keyword + " ";
                else return projects;
            } else {
                sql += "WHERE ShipName LIKE '%" + keyword + "%' ";
            }
        }
        sql += "ORDER BY ProjectID ASC";

        PGresult* res = db.exec(sql);
        if (PQresultStatus(res) != PGRES_TUPLES_OK) {
            PQclear(res); throw runtime_error("Dashboard Query Failed");
        }

        int rows = PQntuples(res);
        for (int i = 0; i < rows; i++) {
            projects.push_back({
                PQgetvalue(res, i, 0), PQgetvalue(res, i, 1), PQgetvalue(res, i, 2),
                PQgetvalue(res, i, 3), PQgetvalue(res, i, 4), PQgetvalue(res, i, 5)
            });
        }
        PQclear(res);
        return projects;
    }

    // [기능 1-2] 프로젝트 상세
    ProjectDetailDTO getProjectDetail(int pid) {
        DBConnection db;
        ProjectDetailDTO detail;
        string pid_str = to_string(pid);

        // 1. 기본 정보
        PGresult* res = db.exec("SELECT ProjectID, ShipName, ShipType, TO_CHAR(ContractDate, 'YYYY-MM-DD'), TO_CHAR(DeliveryDueDate, 'YYYY-MM-DD'), Status FROM ShipProject WHERE ProjectID = " + pid_str);
        if (PQntuples(res) == 0) { PQclear(res); throw runtime_error("Project Not Found"); }
        
        detail.id = PQgetvalue(res, 0, 0);
        detail.ship_name = PQgetvalue(res, 0, 1);
        detail.ship_type = PQgetvalue(res, 0, 2);
        detail.contract_date = PQgetvalue(res, 0, 3);
        detail.delivery_date = PQgetvalue(res, 0, 4);
        detail.status = PQgetvalue(res, 0, 5);
        PQclear(res);

        // 2. 비용
        res = db.exec("SELECT COALESCE(SUM(pol.Quantity * pol.UnitPrice), 0) FROM PurchaseOrder po JOIN PurchaseOrderLine pol ON po.PO_ID = pol.PO_ID WHERE po.ProjectID = " + pid_str);
        long long total_cost = stoll(PQgetvalue(res, 0, 0));
        detail.total_cost = to_string(total_cost);
        PQclear(res);

        // 3. Top 3
        res = db.exec("SELECT s.Name, SUM(pol.Quantity * pol.UnitPrice) as Total FROM PurchaseOrder po JOIN PurchaseOrderLine pol ON po.PO_ID = pol.PO_ID JOIN Supplier s ON po.SupplierID = s.SupplierID WHERE po.ProjectID = " + pid_str + " GROUP BY s.Name ORDER BY Total DESC LIMIT 3");
        for(int i=0; i<PQntuples(res); i++) {
            detail.top_suppliers.push_back({to_string(i+1), PQgetvalue(res, i, 0), PQgetvalue(res, i, 1)});
        }
        PQclear(res);

        // 4. 탄소
        res = db.exec("SELECT EmissionType, SUM(Amount) FROM CarbonEmissionRecord WHERE ProjectID = " + pid_str + " OR DeliveryID IN (SELECT DeliveryID FROM Delivery d JOIN PurchaseOrder po ON d.PO_ID = po.PO_ID WHERE po.ProjectID = " + pid_str + ") GROUP BY EmissionType");
        double total_c = 0, trans_c = 0, store_c = 0;
        for(int i=0; i<PQntuples(res); i++) {
            string type = PQgetvalue(res, i, 0);
            double amt = stod(PQgetvalue(res, i, 1));
            total_c += amt;
            if(type == "운송") trans_c += amt; else if(type == "보관") store_c += amt;
        }
        char buf[50];
        snprintf(buf, sizeof(buf), "%.1f", total_c); detail.total_carbon = buf;
        snprintf(buf, sizeof(buf), "%.1f", trans_c); detail.transport_carbon = buf;
        snprintf(buf, sizeof(buf), "%.1f", store_c); detail.storage_carbon = buf;
        PQclear(res);

        double intensity = (total_cost > 0) ? total_c / (total_cost / 1000000.0) : 0.0;
        snprintf(buf, sizeof(buf), "%.2f", intensity); detail.carbon_intensity = buf;

        return detail;
    }

    // [기능 2] 발주 폼 데이터
    void getOrderFormData(crow::mustache::context& ctx) {
        DBConnection db;
        auto fetch = [&](const string& q, const string& k, const vector<string>& f) {
            PGresult* r = db.exec(q);
            for(int i=0; i<PQntuples(r); i++) {
                ctx[k][i]["id"] = PQgetvalue(r, i, 0);
                ctx[k][i]["display_name"] = string("[") + PQgetvalue(r, i, 0) + "] " + PQgetvalue(r, i, 1);
                for(size_t j=0; j<f.size(); j++) ctx[k][i][f[j]] = PQgetvalue(r, i, j+2);
            }
            PQclear(r);
        };
        fetch("SELECT ProjectID, ShipName FROM ShipProject ORDER BY ProjectID", "projects", {});
        fetch("SELECT SupplierID, Name FROM Supplier ORDER BY SupplierID", "suppliers", {});
        fetch("SELECT WarehouseID, Name, Location FROM Warehouse ORDER BY WarehouseID", "warehouses", {"location"});
        fetch("SELECT PartID, Name, Unit FROM Part ORDER BY PartID", "parts", {"unit"});
    }

    // [기능 2] 트랜잭션 (SQL 기반 탄소량 자동 계산)
    string processOrderTransaction(int pid, int sid, int wid, const crow::json::rvalue& items) {
        DBConnection db;
        PGconn* conn = db.get();

        Logger::info("Starting Transaction for Order...");
        PGresult* res = PQexec(conn, "BEGIN");
        if (PQresultStatus(res) != PGRES_COMMAND_OK) {
            PQclear(res); 
            Logger::error("Transaction Begin Failed");
            throw runtime_error("Transaction Start Failed");
        }
        PQclear(res);

        try {
            // 1. PO 생성
            string sql = "INSERT INTO PurchaseOrder (ProjectID, SupplierID, Engineer, Status, UserID, OrderDate) VALUES (" + to_string(pid) + ", " + to_string(sid) + ", '김엔지', '발주완료', 2, CURRENT_DATE) RETURNING PO_ID";
            res = PQexec(conn, sql.c_str());
            if (PQresultStatus(res) != PGRES_TUPLES_OK) throw runtime_error("PO Insert Failed");
            int po_id = stoi(PQgetvalue(res, 0, 0));
            PQclear(res);

            // 2. Delivery 생성 (Distance는 100km로 저장)
            sql = "INSERT INTO Delivery (ArrivalDate, Status, PO_ID, TransportMode, Distance) VALUES (CURRENT_DATE, '부분입고', " + to_string(po_id) + ", 'Truck', 100) RETURNING DeliveryID";
            res = PQexec(conn, sql.c_str());
            if (PQresultStatus(res) != PGRES_TUPLES_OK) {
                string dbErr = PQerrorMessage(conn);
                PQclear(res);
                throw runtime_error("Delivery Insert Failed: " + dbErr);
            }
            int delivery_id = stoi(PQgetvalue(res, 0, 0));
            PQclear(res);

            // 3. Items (발주 항목 및 입고 처리)
            int line_id = 1;
            for (const auto& item : items) {
                int part_id = item["part_id"].i();
                int qty = item["quantity"].i();
                int price = item["unit_price"].i();

                // 3-1. PurchaseOrderLine
                sql = "INSERT INTO PurchaseOrderLine (PO_ID, LineID, PartID, Quantity, UnitPrice, RequestedDate) VALUES (" 
                      + to_string(po_id) + ", " + to_string(line_id) + ", " + to_string(part_id) + ", " 
                      + to_string(qty) + ", " + to_string(price) + ", CURRENT_DATE)";
                res = PQexec(conn, sql.c_str());
                if (PQresultStatus(res) != PGRES_COMMAND_OK) throw runtime_error("Line Insert Failed");
                PQclear(res);

                // 3-2. Delivery Content (50% 입고)
                int recv_qty = (qty / 2 < 1) ? 1 : qty / 2;
                sql = "INSERT INTO Delivery_Content VALUES (" + to_string(delivery_id) + ", " + to_string(po_id) + ", " + to_string(line_id) + ", " + to_string(recv_qty) + ", '초기 입고(50%)')";
                res = PQexec(conn, sql.c_str());
                if (PQresultStatus(res) != PGRES_COMMAND_OK) throw runtime_error("Delivery Content Failed");
                PQclear(res);

                // 3-3. Inventory Update
                sql = "INSERT INTO Inventory (WarehouseID, PartID, Quantity) VALUES (" + to_string(wid) + ", " + to_string(part_id) + ", " + to_string(recv_qty) + ") ON CONFLICT (WarehouseID, PartID) DO UPDATE SET Quantity = Inventory.Quantity + " + to_string(recv_qty);
                res = PQexec(conn, sql.c_str());
                if (PQresultStatus(res) != PGRES_COMMAND_OK) throw runtime_error("Inventory Update Failed");
                PQclear(res);

                line_id++;
            }

            // 4. 탄소 배출 기록 자동 생성 (SQL JOIN 활용)
            // C++ 계산 없이, DB에 있는 값(Distance, BaseCarbonFactor, Qty)을 조인하여 한 번에 계산
            sql = "INSERT INTO CarbonEmissionRecord (EmissionType, Amount, Methodology, RecordDate, ProjectID, DeliveryID) "
                  "SELECT '운송', SUM(P.BaseCarbonFactor * DC.ReceivedQuantity * D.Distance), 'Distance-Based-Calc', CURRENT_DATE, " + to_string(pid) + ", " + to_string(delivery_id) + " "
                  "FROM Delivery D "
                  "JOIN Delivery_Content DC ON D.DeliveryID = DC.DeliveryID "
                  "JOIN PurchaseOrderLine POL ON DC.PO_ID = POL.PO_ID AND DC.LineID = POL.LineID "
                  "JOIN Part P ON POL.PartID = P.PartID "
                  "WHERE D.DeliveryID = " + to_string(delivery_id) + " "
                  "GROUP BY D.DeliveryID";
            
            res = PQexec(conn, sql.c_str());
            if (PQresultStatus(res) != PGRES_COMMAND_OK) {
                string dbErr = PQerrorMessage(conn);
                PQclear(res);
                throw runtime_error("Carbon Record Insert Failed: " + dbErr);
            }
            PQclear(res);

            // 5. 커밋
            res = PQexec(conn, "COMMIT");
            PQclear(res);
            Logger::info("Transaction Committed Successfully (PO ID: " + to_string(po_id) + ")");
            return "발주 및 초기 입고 완료 (PO ID: " + to_string(po_id) + ")";

        } catch (...) {
            PQexec(conn, "ROLLBACK");
            Logger::error("Transaction Rolled Back due to error");
            throw;
        }
    }

    // [기능 3] 공급업체 리포트
    vector<SupplierDTO> getSupplierReport(const vector<string>& filters, string min_rate, string max_rate) {
        DBConnection db;
        vector<SupplierDTO> list;
        string sql = "SELECT * FROM (SELECT s.SupplierID, s.Name, s.Country, TRIM(s.ESG_Rating) as ESG_Rating, (SELECT COALESCE(SUM(pol.Quantity * pol.UnitPrice), 0) FROM PurchaseOrder po JOIN PurchaseOrderLine pol ON po.PO_ID = pol.PO_ID WHERE po.SupplierID = s.SupplierID) as TotalAmount, (SELECT COUNT(*) FROM PurchaseOrder po JOIN Delivery d ON po.PO_ID = d.PO_ID WHERE po.SupplierID = s.SupplierID) as TotalDel, (SELECT COUNT(*) FROM PurchaseOrder po JOIN Delivery d ON po.PO_ID = d.PO_ID WHERE po.SupplierID = s.SupplierID AND d.Status = '지연') as DelayedDel FROM Supplier s) as T WHERE 1=1 ";
        
        if (!filters.empty()) {
            sql += "AND ESG_Rating IN (";
            for(size_t i=0; i<filters.size(); i++) sql += "'" + filters[i] + "'" + (i < filters.size()-1 ? "," : "");
            sql += ") ";
        }
        if (!min_rate.empty() || !max_rate.empty()) {
            sql += "AND (CASE WHEN TotalDel = 0 THEN 0 ELSE (CAST(DelayedDel AS FLOAT) / TotalDel * 100) END) ";
            if (!min_rate.empty() && !max_rate.empty()) sql += "BETWEEN " + min_rate + " AND " + max_rate + " ";
            else if (!min_rate.empty()) sql += ">= " + min_rate + " ";
            else if (!max_rate.empty()) sql += "<= " + max_rate + " ";
        }
        sql += "ORDER BY SupplierID ASC";

        PGresult* res = db.exec(sql);
        for(int i=0; i<PQntuples(res); i++) {
            int total = stoi(PQgetvalue(res, i, 5)), delayed = stoi(PQgetvalue(res, i, 6));
            double rate = (total > 0) ? (double)delayed/total*100.0 : 0.0;
            char buf[10]; snprintf(buf, sizeof(buf), "%.1f", rate);
            list.push_back({
                PQgetvalue(res, i, 0), PQgetvalue(res, i, 1), PQgetvalue(res, i, 2), PQgetvalue(res, i, 3), PQgetvalue(res, i, 4),
                buf, to_string(delayed), to_string(total), (rate > 0 ? "text-danger" : "text-success")
            });
        }
        PQclear(res);
        return list;
    }

    // [기능 3-2] 상세
    SupplierDetailDTO getSupplierDetail(int sid, int page) {
        DBConnection db;
        SupplierDetailDTO d;
        int limit = 5, offset = (page-1)*limit;

        PGresult* res = db.exec("SELECT Name, Country, ESG_Rating, Manager, Contact FROM Supplier WHERE SupplierID = " + to_string(sid));
        if (PQntuples(res) == 0) { PQclear(res); throw runtime_error("Supplier Not Found"); }
        d.id = to_string(sid); d.name = PQgetvalue(res, 0, 0); d.country = PQgetvalue(res, 0, 1); d.esg_rating = PQgetvalue(res, 0, 2); d.manager = PQgetvalue(res, 0, 3); d.contact = PQgetvalue(res, 0, 4);
        PQclear(res);

        res = db.exec("SELECT PO.PO_ID, TO_CHAR(PO.OrderDate, 'YYYY-MM-DD'), PO.Status, CASE WHEN EXISTS(SELECT 1 FROM Delivery D WHERE D.PO_ID = PO.PO_ID AND D.Status = '지연') THEN '지연' ELSE '정상' END FROM PurchaseOrder PO WHERE PO.SupplierID = " + to_string(sid) + " ORDER BY PO.OrderDate DESC LIMIT " + to_string(limit+1) + " OFFSET " + to_string(offset));
        int rows = PQntuples(res);
        d.has_next = (rows > limit);
        if(d.has_next) rows = limit;
        for(int i=0; i<rows; i++) d.orders.push_back({PQgetvalue(res, i, 0), PQgetvalue(res, i, 1), PQgetvalue(res, i, 2), PQgetvalue(res, i, 3)});
        PQclear(res);

        d.current_page = page; d.has_prev = (page > 1); d.prev_page = page - 1; d.next_page = page + 1;
        return d;
    }
};