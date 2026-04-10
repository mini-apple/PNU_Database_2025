-- [1] 데이터만 초기화 (테이블은 유지)
-- RESTART IDENTITY: ID 번호를 1번부터 다시 시작
-- CASCADE: 연결된 데이터(외래키)도 함께 삭제
TRUNCATE TABLE CarbonEmissionRecord, Delivery_Content, Delivery, PurchaseOrderLine, PurchaseOrder, Inventory, Part_Supplier_Info, Part, Warehouse, Supplier, ShipProject, users, Shipyard RESTART IDENTITY CASCADE;

-- [2] 데이터 삽입 (BOOLEAN 적용: true/false)

-- 1. Shipyard
INSERT INTO Shipyard (ShipyardID, Name, Region, DivisionName, EstablishedDate) VALUES
(1, 'PNU 부산조선소', '부산', '상선사업부', '1990-01-01'),
(2, 'PNU 울산조선소', '울산', '해양플랜트사업부', '2000-05-15');

-- 2. users
INSERT INTO users (UserID, Name, Email, Affiliation) VALUES
(1, '김관리', 'admin@pnu.edu', '조선소 관리팀'),
(2, '박엔지', 'eng@pnu.edu', '자재 구매팀'),
(3, '이감사', 'audit@external.com', '외부 감사기관');

-- 3. ShipProject
INSERT INTO ShipProject (ProjectID, ShipName, ShipType, ContractDate, DeliveryDueDate, Status, ShipyardID, UserID) VALUES
(1, 'PNU-LNG 2025호', 'LNG 운반선', '2024-01-10', '2026-06-30', '건조 중', 1, 1),
(2, 'PNU-Container 101호', '컨테이너선', '2023-11-01', '2025-12-31', '인도 완료', 1, 1),
(3, 'PNU-Bulk 303호', '벌크선', '2025-01-15', '2027-03-20', '계약 완료', 1, 2),
(4, 'PNU-Tanker 505호', '유조선', '2024-05-20', '2026-11-15', '건조 중', 1, 2),
(5, 'PNU-Ferry 707호', '여객선', '2023-08-10', '2025-02-28', '건조 중', 1, 1),
(6, 'PNU-Drillship 909호', '드릴십', '2022-12-01', '2025-10-10', '건조 중', 2, 1),
(7, 'PNU-LNG 2026호', 'LNG 운반선', '2024-09-01', '2027-01-01', '계약 완료', 2, 2),
(8, 'PNU-FPSO 808호', '부유식생산설비', '2023-05-05', '2026-08-30', '설계 중', 2, 1),
(9, 'PNU-Icebreaker 001호', '쇄빙선', '2025-01-01', '2028-01-01', '계약 완료', 2, 2),
(10, 'PNU-Submarine 007호', '특수잠수함', '2024-12-01', '2029-05-05', '계약 완료', 2, 1);

-- 4. Supplier
INSERT INTO Supplier (SupplierID, Name, Country, Manager, Contact, ESG_Rating) VALUES
(1, '포스코(POSCO)', 'Korea', '정철강', '010-1111-2222', 'A'),
(2, '현대제철', 'Korea', '김제철', '010-2222-3333', 'B'),
(3, 'General Valve', 'USA', 'Tom Smith', '+1-202-555-0199', 'C'),
(4, 'Nippon Paint', 'Japan', 'Yamada Taro', '+81-3-1234-5678', 'A'),
(5, 'Bad Supplier Inc', 'China', 'Li Wei', '+86-10-1234-5678', 'D'),
(6, 'Siemens Energy', 'Germany', 'Hans Muller', '+49-30-9876-5432', 'A'),
(7, 'Wartsila', 'Finland', 'Mika Hakkinen', '+358-9-1111-2222', 'B'),
(8, '부산볼트', 'Korea', '박나사', '010-4444-5555', 'C'),
(9, 'Shanghai Heavy', 'China', 'Wang Lei', '+86-21-9999-8888', 'D'),
(10, 'KCC 페인트', 'Korea', '이도료', '010-7777-8888', 'B');

-- 5. Warehouse (BOOLEAN 데이터: true/false)
INSERT INTO Warehouse (WarehouseID, Name, Location, TemperatureControl) VALUES
(1, '부산 제1 자재관', '부산조선소 A구역', false), 
(2, '부산 제2 야적장', '부산조선소 B구역', false),
(3, '부산 위험물창고', '부산조선소 외곽', false), 
(4, '부산 의장품창고', '부산조선소 C구역', false),
(5, '부산 도료창고', '부산조선소 도장동', false), 
(6, '울산 제1 물류센터', '울산조선소 정문', false),
(7, '울산 대형 야적장', '울산조선소 해안측', false), 
(8, '울산 엔진부품창고', '울산조선소 엔진동', false),
(9, '울산 정밀부품실', '울산조선소 연구동', false), 
(10, '울산 식품/냉동창고', '울산조선소 지하', true);

-- 6. Part
INSERT INTO Part (PartID, Name, Spec, Unit, BaseCarbonFactor) VALUES
(1, '선박용 고장력 강판', '표준형', '톤', 1.8), 
(2, '대형 엔진 피스톤', '대형', '개', 0.5),
(3, '고압 밸브', '소형', '개', 0.1), 
(4, '방오 페인트', 'A급', '리터', 0.05),
(5, '네비게이션 레이더', '최신형', '세트', 2.0), 
(6, '구명정', '50인승', '개', 1.5),
(7, '용접봉 세트', '일반형', '박스', 0.2), 
(8, '선실용 에어컨', '벽걸이', '개', 0.8),
(9, '유압 펌프', '고출력', '개', 0.3), 
(10, 'LED 조명등', '20W', '개', 0.01);

-- 7. Part_Supplier_Info
INSERT INTO Part_Supplier_Info (PartID, SupplierID, UnitPrice, LeadTime, MinOrderQuantity) VALUES
(1, 1, 1000000, 14, 10),
(1, 2, 950000, 20, 20),
(3, 3, 50000, 30, 5),
(4, 10, 20000, 7, 50),
(9, 6, 2000000, 45, 1);

-- 8. PurchaseOrder
INSERT INTO PurchaseOrder (PO_ID, OrderDate, Status, Engineer, ProjectID, SupplierID, UserID) 
VALUES (101, '2024-02-01', '발주완료', '박엔지', 1, 1, 2);
INSERT INTO PurchaseOrder (PO_ID, OrderDate, Status, Engineer, ProjectID, SupplierID, UserID) 
VALUES (102, '2024-03-01', '발주완료', '박엔지', 2, 5, 2);

-- 9. PurchaseOrderLine
INSERT INTO PurchaseOrderLine (PO_ID, LineID, Quantity, UnitPrice, RequestedDate, PartID) VALUES 
(101, 1, 10, 1000000, '2024-02-15', 1),
(102, 1, 5, 50000, '2024-03-15', 3);

-- 10. Delivery
INSERT INTO Delivery (DeliveryID, ArrivalDate, TransportMode, Distance, Status, PO_ID) 
VALUES (1, '2024-02-05', 'Truck', 50, '정상', 101);
INSERT INTO Delivery (DeliveryID, ArrivalDate, TransportMode, Distance, Status, PO_ID) 
VALUES (2, '2024-03-20', 'Ship', 500, '지연', 102);

-- 11. Delivery_Content
INSERT INTO Delivery_Content (DeliveryID, PO_ID, LineID, ReceivedQuantity, InspectionResult) VALUES
(1, 101, 1, 10, '양호'), 
(2, 102, 1, 5, '일부 파손');

-- 12. CarbonEmissionRecord
INSERT INTO CarbonEmissionRecord (RecordID, EmissionType, Amount, Methodology, RecordDate, ProjectID, DeliveryID) VALUES
(1, '운송', 500.5, 'Fuel-Based', '2024-02-05', 1, 1),
(2, '보관', 100.0, 'Electricity', '2024-03-01', 1, NULL),
(3, '운송', 1200.0, 'Fuel-Based', '2024-03-20', 2, 2);

-- 13. Inventory
INSERT INTO Inventory (WarehouseID, PartID, Quantity) VALUES
(1, 1, 50),
(4, 3, 100);




-- [15] 시퀀스(번호표) 자동 재설정 (데이터 입력 후 필수)
SELECT setval(pg_get_serial_sequence('Delivery', 'deliveryid'), (SELECT MAX(DeliveryID) FROM Delivery));
SELECT setval(pg_get_serial_sequence('PurchaseOrder', 'po_id'), (SELECT MAX(PO_ID) FROM PurchaseOrder));
SELECT setval(pg_get_serial_sequence('CarbonEmissionRecord', 'recordid'), (SELECT MAX(RecordID) FROM CarbonEmissionRecord));
SELECT setval(pg_get_serial_sequence('ShipProject', 'projectid'), (SELECT MAX(ProjectID) FROM ShipProject));
SELECT setval(pg_get_serial_sequence('Supplier', 'supplierid'), (SELECT MAX(SupplierID) FROM Supplier));
SELECT setval(pg_get_serial_sequence('Warehouse', 'warehouseid'), (SELECT MAX(WarehouseID) FROM Warehouse));
SELECT setval(pg_get_serial_sequence('Part', 'partid'), (SELECT MAX(PartID) FROM Part));
SELECT setval(pg_get_serial_sequence('users', 'userid'), (SELECT MAX(UserID) FROM users));
SELECT setval(pg_get_serial_sequence('Shipyard', 'shipyardid'), (SELECT MAX(ShipyardID) FROM Shipyard));






