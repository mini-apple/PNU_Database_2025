# 📊 테스트 데이터셋 상세 안내

이 프로젝트의 기능 검증을 위해 구성된 테스트 데이터셋(`test_dataset.sql`)에 대한 설명입니다.

## 🏗️ 데이터베이스 스키마 구조

본 시스템은 선박 건조 환경을 반영하여 다음과 같은 관계형 데이터베이스 구조를 가집니다:

- **Shipyard**: 선박 건조소 (부산, 울산 등)
- **users**: 시스템 사용자 (관리자, 엔지니어, 감사관)
- **ShipProject**: 선박 건조 프로젝트 (LNG선, 컨테이너선 등)
- **Supplier**: 기자재 공급업체 (ESG 등급 A~D 포함)
- **Warehouse**: 자재 보관 창고 (온도 조절 여부 등)
- **Part**: 배 부품 정보 (단위 및 탄소 계수 관리)
- **PurchaseOrder (PO)**: 발주서 정보
- **Delivery**: 배송 및 납기 정보 (지연 여부 확인 가능)
- **CarbonEmissionRecord**: 탄소 배출량 기록

## 🧪 테스트 시나리오 데이터

### 1. 프로젝트 및 상태
- **건조 중**: PNU-LNG 2025호 등
- **인도 완료**: PNU-Container 101호
- **설계 중**: PNU-FPSO 808호 등 다양한 상태의 데이터를 포함하여 대시보드 필터링 테스트가 가능합니다.

### 2. 공급업체 및 ESG 등급
- **Rating A**: 포스코, Wartsila 등 (신뢰도 높음)
- **Rating D**: Shanghai Heavy 등 (위험군)
- 등급별 필터링 및 공급업체 리포트 화면 테스트용 데이터를 제공합니다.

### 3. 탄소 배출 모델
- 부품별 `BaseCarbonFactor`가 설정되어 있으며, 발주 시 거리에 비례하여 운송 탄소량이 자동 계산되도록 구성되어 있습니다.

### 4. 재고 및 입고
- `Inventory` 테이블을 통해 창고별 부품 재고 현황을 관리하며, 발주 트랜잭션 성공 시 수량이 자동으로 합산되는 로직을 검증할 수 있습니다.

## 🛠️ 데이터 초기화 방법

데이터를 초기화하고 다시 로드하려면 SQL 파일 상단의 `TRUNCATE` 명령어를 실행한 후 데이터를 다시 입력하세요.

```sql
-- 모든 데이터 삭제 및 ID 초기화
TRUNCATE TABLE CarbonEmissionRecord, Delivery_Content, Delivery, PurchaseOrderLine, PurchaseOrder, Inventory, Part_Supplier_Info, Part, Warehouse, Supplier, ShipProject, users, Shipyard RESTART IDENTITY CASCADE;
```
