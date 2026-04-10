# Marine SCM & ESG Management System

본 프로젝트는 선박 건조 프로세스의 공급망 관리(SCM)와 탄소 배출량(ESG) 추적을 결합한 웹 애플리케이션입니다. C++기반의 고성능 서버 구축과 데이터베이스 트랜잭션 처리를 학습하기 위한 목적으로 제작되었습니다.

## 🚀 주요 기능

### 1. 대시보드 및 프로젝트 관리
- 모든 선박 건조 프로젝트의 실시간 상태 확인
- 프로젝트별 상세 정보(비율, 예산, 상태) 조회
- 특정 프로젝트 검색 기능 (ID 또는 선박명)

### 2. ESG 및 탄소 발자국 추적
- 프로젝트별 총 탄소 배출량 및 탄소 집약도(Intensity) 자동 계산
- 운송(Distance-based) 및 보관 과정의 탄소 배출 데이터 시각화
- 부품별 탄소 계수(Base Carbon Factor) 관리

### 3. 공급업체 분석 및 리포트
- 공급업체별 ESG 등급(A~D) 및 국가별 분류
- 납기 지연율(Delay Rate) 계산 및 위험도 표시
- 공급업체 상세 발주 이력 및 페이지네이션 지원

### 4. 스마트 발주 트랜잭션 시스템
- **원자적 트랜잭션**: 발주서 생성, 배송 예약, 재고 업데이트를 한 번에 처리
- **자동 계산**: 발주와 동시에 거리와 중량을 기반으로 탄소 배출량을 SQL Join을 통해 자동 기록
- **실시간 재고 관리**: 입고 처리에 따른 창고별 재고 현황 자동 업데이트

---

## 🛠 Tech Stack

- **Language**: C++17
- **Web Framework**: [Crow (Micro C++ Framework)](https://crowcpp.org/)
- **Template Engine**: Mustache
- **Database**: PostgreSQL (using `libpq`)
- **OS**: Ubuntu (WSL)
- **Tooling**: CMake, PostgreSQL Client

---

## 📂 프로젝트 구조

```text
.
├── hw10_code/
│   ├── src/
│   │   ├── main.cpp         # 라우팅 및 컨트롤러 로직
│   │   ├── repository.hpp   # DB Access Layer (비즈니스 로직 및 트랜잭션)
│   │   └── common.h         # DTO, Logger, Config 유틸리티
│   ├── templates/           # UI 화면 정의 (Mustache 템플릿)
│   ├── static/              # CSS/JS 정적 파일
│   └── CMakeLists.txt       # 빌드 구성 파일
├── test_dataset.sql         # 초기 데이터 셋 구축 SQL
└── README.md                # 프로젝트 안내서
```

---

## ⚙️ 실행 방법

### 1. 개발 환경 필수 요소
- C++ 17 지원 컴파일러 (g++)
- PostgreSQL DB 및 `libpq-dev` 라이브러리
- CMake 3.10 이상

### 2. 데이터베이스 초기화
제공된 `test_dataset.sql`을 사용하여 PostgreSQL에 테이블 및 기초 데이터를 로드합니다.

```bash
psql -U [username] -d [database_name] -f test_dataset.sql
```

### 3. 빌드 및 실행
`hw10_code` 디렉토리 내에서 빌드를 수행합니다.

```bash
cd hw10_code
mkdir build && cd build
cmake ..
make
./scm_app
```

---

## 📝 라이선스 및 작성자
- **작성자**: 신의철 (202014325)
- **용도**: 데이터베이스 시스템 및 SCM 설계 과제물
