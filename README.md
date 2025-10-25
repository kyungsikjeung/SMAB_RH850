# RH850 VSCode Test Project

## 프로젝트 개요
이 프로젝트는 Renesas RH850 마이크로컨트롤러(R7F701647)용 임베디드 소프트웨어 프로젝트입니다. 
SMC(Smart Configurator)를 사용하여 생성된 코드 기반으로 타이머 스케줄러와 핀 구성 관리를 포함합니다.

## 프로젝트 구조

### 레이어드 아키텍처 제안

현재 프로젝트를 다음과 같은 3레이어 구조로 재구성하는 것을 제안합니다:

```
Application Layer (애플리케이션 레이어)
    ↓ API calls
RTE Layer (Runtime Environment 레이어) 
    ↓ Hardware abstraction
BSW Layer (Basic Software 레이어)
```

### 제안된 디렉토리 구조
```
vscodetest/
├── src/
│   ├── application/              # 애플리케이션 레이어
│   │   ├── app_main.c           # 애플리케이션 메인 로직
│   │   ├── app_scheduler.c      # 애플리케이션 스케줄링 로직
│   │   ├── app_tasks.c          # 애플리케이션 태스크들
│   │   └── include/
│   │       ├── app_main.h
│   │       ├── app_scheduler.h
│   │       └── app_tasks.h
│   ├── rte/                     # RTE 레이어
│   │   ├── rte_scheduler.c      # 스케줄러 RTE 컴포넌트
│   │   ├── rte_gpio.c           # GPIO RTE 컴포넌트  
│   │   ├── rte_timer.c          # 타이머 RTE 컴포넌트
│   │   └── include/
│   │       ├── rte_scheduler.h
│   │       ├── rte_gpio.h
│   │       ├── rte_timer.h
│   │       └── rte_types.h      # RTE 공통 타입 정의
│   ├── bsw/                     # BSW 레이어 (기존 smc_gen)
│   │   ├── mcal/                # MCAL (Microcontroller Abstraction Layer)
│   │   │   ├── general/         # 기존 smc_gen/general
│   │   │   ├── schedular/       # 기존 smc_gen/Schedular  
│   │   │   └── gpio/            # 기존 smc_gen/r_pincfg
│   │   └── os/                  # OS 서비스 (필요시)
│   └── boot/                    # 부트 관련
│       ├── boot.asm
│       ├── cstart.asm
│       └── iodefine.h
├── cmake/
├── build/
├── CMakeLists.txt
├── Config.cmake
└── vscodetest.scfg
```

### 현재 디렉토리 구조
```
vscodetest/
├── src/                        # 소스 코드 디렉토리
│   ├── boot.asm               # 부트 어셈블리 코드
│   ├── cstart.asm            # C 스타트업 어셈블리 코드
│   ├── iodefine.h            # I/O 레지스터 정의
│   └── smc_gen/              # SMC 생성 코드
│       ├── general/          # 일반 시스템 코드
│       ├── r_pincfg/         # 핀 구성 관리
│       └── Schedular/        # 타이머 스케줄러
├── cmake/                     # CMake 설정 파일들
├── build/                     # 빌드 결과물
├── CMakeLists.txt            # 메인 CMake 설정
├── Config.cmake              # 프로젝트 설정
└── vscodetest.scfg          # SMC 구성 파일
```

## 레이어드 아키텍처 클래스 다이어그램

```mermaid
classDiagram
    %% Application Layer
    class AppMain {
        +app_main() void
        +app_init() void
        +app_cyclic_task() void
        +app_shutdown() void
    }

    class AppScheduler {
        +app_scheduler_init() void
        +app_add_task(task_id, period) void
        +app_remove_task(task_id) void
        +app_task_manager() void
    }

    class AppTasks {
        +task_1ms() void
        +task_10ms() void
        +task_100ms() void
        +task_background() void
    }

    %% RTE Layer
    class RTE_Scheduler {
        +Rte_Scheduler_Init() void
        +Rte_Scheduler_Start() void
        +Rte_Scheduler_Stop() void
        +Rte_Scheduler_GetStatus() RteStatusType
        -scheduler_config : SchedulerConfigType
    }

    class RTE_GPIO {
        +Rte_GPIO_WritePin(pin, value) void
        +Rte_GPIO_ReadPin(pin) boolean
        +Rte_GPIO_ConfigPin(pin, config) void
        -gpio_state : GPIOStateType
    }

    class RTE_Timer {
        +Rte_Timer_Start(timer_id) void
        +Rte_Timer_Stop(timer_id) void
        +Rte_Timer_GetValue(timer_id) uint32
        +Rte_Timer_SetCallback(timer_id, callback) void
        -timer_config : TimerConfigType
    }

    class RTE_Types {
        <<typedef>>
        +RteStatusType
        +SchedulerConfigType
        +GPIOStateType
        +TimerConfigType
    }

    %% BSW Layer (기존 구조)
    class MacroDriver {
        <<header>>
        +DI() void
        +EI() void
        +HALT() void
        +NOP() void
        +MD_OK : status
    }

    class SystemInit {
        +R_Systeminit() void
        +R_Systeminit_UserInit() void
    }

    class ClockControl {
        +R_CGC_Create() void
        +R_CGC_Create_UserInit() void
        +_CGC_MAINOSC_START : uint32
    }

    class TimerUnit {
        <<header>>
        +_TAUJ0_CHANNEL3_INPUT_TAUJ0I3 : uint8
        +_TAUJ0_CHANNEL2_INPUT_TAUJ0I2 : uint8
    }

    class Scheduler {
        +R_Schedular_Create() void
        +R_Schedular_Start() void
        +R_Schedular_Stop() void
        +R_Schedular_Create_UserInit() void
        -_TAUJ00_COMPARE_VALUE : uint32
    }

    class PinConfiguration {
        +R_Pins_Create() void
    }

    class InterruptManager {
        +R_Interrupt_Create() void
        +intvector_table : void*
    }

    class IODefine {
        <<header>>
        %% 하드웨어 레지스터 정의
    }

    %% Application Layer 관계
    AppMain --> AppScheduler : uses
    AppMain --> AppTasks : manages
    AppScheduler --> AppTasks : schedules

    %% Application to RTE 관계
    AppMain --> RTE_Scheduler : calls
    AppMain --> RTE_GPIO : calls
    AppScheduler --> RTE_Timer : calls
    AppTasks --> RTE_GPIO : calls
    AppTasks --> RTE_Timer : calls

    %% RTE Layer 관계
    RTE_Scheduler --> RTE_Types : uses
    RTE_GPIO --> RTE_Types : uses
    RTE_Timer --> RTE_Types : uses

    %% RTE to BSW 관계
    RTE_Scheduler --> Scheduler : abstracts
    RTE_GPIO --> PinConfiguration : abstracts
    RTE_Timer --> TimerUnit : abstracts

    %% BSW Layer 관계 (기존 유지)
    MacroDriver --> IODefine : includes
    Scheduler --> TimerUnit : uses
    Scheduler --> MacroDriver : uses
    SystemInit --> ClockControl : initializes
    SystemInit --> PinConfiguration : initializes
    SystemInit --> Scheduler : initializes
    SystemInit --> InterruptManager : initializes
    ClockControl --> MacroDriver : extends
    InterruptManager --> MacroDriver : extends

    %% 스타일링
    classDef applicationLayer fill:#e8f5e8,stroke:#4caf50,stroke-width:2px
    classDef rteLayer fill:#e3f2fd,stroke:#2196f3,stroke-width:2px
    classDef bswLayer fill:#fff3e0,stroke:#ff9800,stroke-width:2px
    classDef headerFile fill:#f3e5f5,stroke:#9c27b0,stroke-width:1px

    %% Application Layer
    class AppMain:::applicationLayer
    class AppScheduler:::applicationLayer
    class AppTasks:::applicationLayer

    %% RTE Layer
    class RTE_Scheduler:::rteLayer
    class RTE_GPIO:::rteLayer
    class RTE_Timer:::rteLayer
    class RTE_Types:::rteLayer

    %% BSW Layer
    class MacroDriver:::bswLayer
    class SystemInit:::bswLayer
    class ClockControl:::bswLayer
    class Scheduler:::bswLayer
    class PinConfiguration:::bswLayer
    class InterruptManager:::bswLayer

    %% Header Files
    class TimerUnit:::headerFile
    class IODefine:::headerFile
```

## 레이어별 구현 가이드

### 1. **Application Layer (애플리케이션 레이어)**

애플리케이션별 비즈니스 로직을 담당하는 최상위 레이어입니다.

#### 주요 특징:
- 하드웨어에 독립적인 순수 애플리케이션 로직
- RTE 인터페이스를 통해서만 하위 레이어 접근
- 주기적/비주기적 태스크 관리
- 애플리케이션별 상태 머신

#### 구현 예시:
```c
// app_main.c
#include "rte_scheduler.h"
#include "rte_gpio.h"

void app_main(void)
{
    app_init();
    
    while(1)
    {
        app_cyclic_task();
        // 스케줄러가 관리하는 태스크들은 인터럽트에서 호출
    }
}

void app_init(void)
{
    // RTE를 통한 초기화
    Rte_Scheduler_Init();
    
    // 애플리케이션 태스크 등록
    app_scheduler_init();
}
```

### 2. **RTE Layer (Runtime Environment)**

애플리케이션과 BSW 사이의 추상화 레이어입니다.

#### 주요 특징:
- 표준화된 API 제공
- 하드웨어 추상화
- 타입 정의 및 에러 핸들링
- 컴포넌트 간 통신 인터페이스

#### 구현 예시:
```c
// rte_scheduler.h
typedef enum {
    RTE_E_OK = 0,
    RTE_E_NOK,
    RTE_E_TIMEOUT
} RteStatusType;

typedef struct {
    uint32 period_ms;
    void (*task_function)(void);
    uint8 priority;
} SchedulerConfigType;

// API 함수들
RteStatusType Rte_Scheduler_Init(void);
RteStatusType Rte_Scheduler_Start(void);
RteStatusType Rte_Scheduler_AddTask(const SchedulerConfigType* config);
```

```c
// rte_scheduler.c
#include "rte_scheduler.h"
#include "Schedular.h"  // BSW 레이어 접근

RteStatusType Rte_Scheduler_Init(void)
{
    R_Schedular_Create();
    return RTE_E_OK;
}

RteStatusType Rte_Scheduler_Start(void)
{
    R_Schedular_Start();
    return RTE_E_OK;
}
```

### 3. **BSW Layer (Basic Software)**

하드웨어와 직접 연동되는 저수준 소프트웨어 레이어입니다.

#### 주요 특징:
- SMC 생성 코드 (기존 smc_gen)
- MCAL (Microcontroller Abstraction Layer)
- 하드웨어 레지스터 직접 제어
- 인터럽트 핸들러

## 마이그레이션 전략

### 단계별 접근법:

#### 1단계: 디렉토리 구조 생성
```bash
mkdir -p src/application/include
mkdir -p src/rte/include  
mkdir -p src/bsw/mcal
mv src/smc_gen src/bsw/mcal/
```

#### 2단계: RTE 레이어 구현
- `rte_types.h`: 공통 타입 정의
- `rte_scheduler.h/.c`: 스케줄러 RTE 컴포넌트
- `rte_gpio.h/.c`: GPIO RTE 컴포넌트
- `rte_timer.h/.c`: 타이머 RTE 컴포넌트

#### 3단계: 애플리케이션 레이어 구현
- `app_main.c`: 기존 `r_cg_main.c`를 애플리케이션 로직으로 분리
- `app_scheduler.c`: 애플리케이션별 스케줄링 로직
- `app_tasks.c`: 주기적 태스크들

#### 4단계: 의존성 정리
- 애플리케이션 → RTE만 접근하도록 수정
- RTE → BSW 접근으로 제한
- 순환 의존성 제거

### CMakeLists.txt 수정 예시:
```cmake
# 레이어별 라이브러리 생성
add_library(bsw_lib 
    src/bsw/mcal/general/*.c
    src/bsw/mcal/schedular/*.c
    src/bsw/mcal/gpio/*.c
)

add_library(rte_lib
    src/rte/rte_scheduler.c
    src/rte/rte_gpio.c
    src/rte/rte_timer.c
)

add_library(app_lib
    src/application/app_main.c
    src/application/app_scheduler.c
    src/application/app_tasks.c
)

# 의존성 설정
target_link_libraries(rte_lib bsw_lib)
target_link_libraries(app_lib rte_lib)
target_link_libraries(${PROJECT_NAME} app_lib rte_lib bsw_lib)
```

## 구현 상태

✅ **완료된 구현:**

1. **디렉토리 구조 생성**: 3레이어 아키텍처에 맞는 폴더 구조 생성
2. **RTE 레이어**: 
   - `rte_types.h`: 공통 타입 정의
   - `rte_scheduler.h/.c`: 스케줄러 RTE 컴포넌트 완전 구현
3. **애플리케이션 레이어**:
   - `app_main.h/.c`: 애플리케이션 메인 로직
   - `app_scheduler.h/.c`: 태스크 등록 및 관리
   - `app_tasks.h/.c`: 주기적 태스크들 (1ms, 10ms, 100ms, 1000ms)
4. **BSW 연동**: 기존 SMC 코드와 새 구조 연결
   - 기존 `r_cg_main.c`에서 `app_main()` 호출
   - `r_Schedular_interrupt`에서 `Rte_Scheduler_MainFunction()` 호출

🔄 **추가 구현 권장사항:**

1. **RTE GPIO 컴포넌트** (`rte_gpio.h/.c`)
2. **RTE Timer 컴포넌트** (`rte_timer.h/.c`) 
3. **BSW 레이어 재구성** (smc_gen → bsw/mcal)
4. **CMakeLists.txt 업데이트** (레이어별 라이브러리)

## 사용 방법

### 1. 빌드 전 확인사항
- 모든 include 경로가 올바른지 확인
- CMakeLists.txt에 새 소스 파일들 추가

### 2. 애플리케이션 태스크 추가
```c
// app_tasks.c에서 원하는 로직 구현
void app_task_10ms(void)
{
    // GPIO 제어 예시 (RTE GPIO 구현 후)
    // Rte_GPIO_WritePin(LED_PIN, toggle_state);
    
    // 센서 읽기 예시
    // sensor_value = Rte_GPIO_ReadPin(SENSOR_PIN);
}
```

### 3. 새로운 태스크 등록
```c
// app_scheduler.c에서 태스크 추가
RteSchedulerConfigType new_task_config;
new_task_config.task_id = 5;
new_task_config.period_ms = 50;  // 50ms 주기
new_task_config.task_function = app_task_50ms;
new_task_config.priority = RTE_TASK_PRIORITY_MEDIUM;

Rte_Scheduler_AddTask(&new_task_config);
```

## 레이어드 아키텍처의 장점

1. **모듈성**: 각 레이어가 독립적으로 개발/테스트 가능
2. **재사용성**: RTE 컴포넌트는 다른 프로젝트에서 재사용 가능
3. **유지보수성**: 하드웨어 변경 시 BSW만 수정, 애플리케이션 영향 최소화
4. **테스트 가능성**: 각 레이어별로 단위 테스트 가능
5. **표준화**: AUTOSAR 스타일의 표준화된 인터페이스

## 주요 컴포넌트 설명

### 1. **메인 어플리케이션** (`r_cg_main.c`)
- **main()**: 프로그램 진입점
- **r_main_userinit()**: 사용자 초기화 함수, 시스템 초기화 호출

### 2. **시스템 초기화** (`r_cg_systeminit.c`)
- **R_Systeminit()**: 전체 시스템 초기화
- 클럭, 핀, 스케줄러, 인터럽트 등 모든 하드웨어 초기화

### 3. **스케줄러** (`Schedular.h/.c`)
- **R_Schedular_Create()**: 스케줄러 생성 및 설정
- **R_Schedular_Start()**: 스케줄러 시작
- **R_Schedular_Stop()**: 스케줄러 정지
- TAUJ 타이머를 기반으로 한 주기적 작업 스케줄링

### 4. **핀 구성** (`Pin.h/.c`)
- **R_Pins_Create()**: GPIO 핀 초기화 및 구성
- 하드웨어 핀 매핑 및 기능 설정

### 5. **클럭 제어** (`r_cg_cgc.h/.c`)
- **R_CGC_Create()**: 시스템 클럭 초기화
- 메인 오실레이터 제어 및 클럭 분주 설정

### 6. **인터럽트 관리** (`r_smc_interrupt.h/.c`)
- **R_Interrupt_Create()**: 인터럽트 벡터 테이블 설정
- 시스템 인터럽트 핸들러 관리

## 빌드 시스템

### CMake 구성
- **CMakeLists.txt**: 메인 빌드 설정
- **Config.cmake**: 프로젝트별 설정
- **cross.cmake**: 크로스 컴파일 설정 (RH850 툴체인)

### 빌드 태스크
1. **renesas-configure**: Renesas 툴체인 구성
2. **cmake-configure**: CMake 프로젝트 구성
3. **cmake-build**: 프로젝트 빌드

### 빌드 명령
```bash
# VS Code에서 Ctrl+Shift+P -> "Tasks: Run Task" -> "Build Project"
# 또는 터미널에서:
cmake --build build --target clean
cmake --build build
```

## 하드웨어 정보
- **MCU**: Renesas RH850/F1K (R7F701647)
- **툴체인**: CC-RH (Renesas C Compiler)
- **아키텍처**: 32-bit RISC

## 개발 환경
- **IDE**: Visual Studio Code
- **빌드 시스템**: CMake + Ninja
- **코드 생성**: Renesas Smart Configurator (SMC)

## 파일 의존성
```
main.c
├── r_smc_entry.h
    ├── r_cg_macrodriver.h
    │   └── iodefine.h
    ├── r_cg_userdefine.h
    ├── r_smc_interrupt.h
    ├── Schedular.h
    │   └── r_cg_tauj.h
    └── r_cg_cgc.h
```

## 라이센스
Copyright (C) 2018, 2024 Renesas Electronics Corporation. All rights reserved.

이 소프트웨어는 Renesas Electronics Corporation에서 제공하며, Renesas 제품과 함께 사용하기 위해서만 제공됩니다.