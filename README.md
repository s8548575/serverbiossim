# Server BIOS POST Simulation

本專案使用 C 語言模擬伺服器開機時 BIOS 會執行的 POST（Power-On Self-Test）流程，包含硬體初始化、狀態檢查、錯誤紀錄與 BMC 回報。

> 注意：這不是真正的 BIOS/UEFI 韌體，而是透過 `C struct` 與 `bit flag` 模擬硬體暫存器狀態，適合作為 BIOS POST 流程與 register bit 操作的學習範例。

## 模擬流程

程式會依序模擬以下 BIOS POST 階段：

1. Power on
2. CPU 初始化
3. Memory 初始化 / DDR training
4. PCIe 裝置偵測與 link training
5. CPU 溫度檢查
6. 風扇控制
7. 向 BMC 回報系統狀態
8. 判斷是否可以交給 bootloader / OS loader

## 核心資料結構

### `SERVER_BIOS_REG`

`SERVER_BIOS_REG` 用來模擬 BIOS register map，包含以下欄位：

| Register | 說明 |
| --- | --- |
| `POST_CODE` | 目前 POST 階段，例如 `0x10`, `0x20`, `0x80`, `0xFF` |
| `CPU_STATUS` | CPU 是否存在、是否初始化完成 |
| `MEMORY_STATUS` | 記憶體是否存在、memory training 是否完成 |
| `PCIE_STATUS` | PCIe 裝置是否存在、link 是否 up |
| `FAN_STATUS` | 風扇是否存在、是否運轉、是否故障 |
| `CPU_TEMP` | CPU 溫度 |
| `FAN_SPEED` | 風扇轉速百分比 |
| `ERROR_STATUS` | 錯誤狀態 bit mask |
| `BIOS_EVENT_LOG` | BIOS 事件紀錄 bit mask |

### `BIOS_TEST_SCENARIO`

`BIOS_TEST_SCENARIO` 用來定義測試情境，例如：

- CPU 是否存在
- Memory 是否存在
- PCIe link 是否成功
- Fan 是否正常運轉
- CPU 溫度是多少

## 各階段邏輯

### CPU Initialization

檢查 `CPU_PRESENT_BIT`。

- 若 CPU 不存在，設定 `ERR_CPU_NOT_FOUND_BIT`
- 若 CPU 存在，設定 `CPU_INIT_DONE_BIT`，並寫入 event log

### Memory Initialization

檢查 memory 是否存在。

- 若 memory 不存在，設定 `ERR_MEMORY_FAIL_BIT`
- 若 memory 存在，模擬 DDR training，並設定 `MEMORY_TRAINING_DONE_BIT`

### PCIe Initialization

檢查 PCIe 裝置與 link training 狀態。

- 若 PCIe device 不存在，設定 `ERR_PCIE_LINK_FAIL_BIT`
- 若 PCIe link training 失敗，也設定 `ERR_PCIE_LINK_FAIL_BIT`
- 若成功，寫入 PCIe initialization event log

### Thermal Check

依照 CPU 溫度判斷系統狀態：

| CPU Temperature | 狀態 | 行為 |
| --- | --- | --- |
| `< 75 C` | Normal | 系統正常 |
| `75 C ~ 89 C` | Warning | 設定 `ERR_TEMP_WARNING_BIT` |
| `>= 90 C` | Critical | 設定 `ERR_TEMP_CRITICAL_BIT` |

### Fan Control

根據風扇狀態與 CPU 溫度調整風扇速度。

| 條件 | 行為 |
| --- | --- |
| 風扇不存在或未運轉 | 設定 fan fail |
| CPU 溫度 `>= 90 C` | 風扇速度設為 `100%` |
| CPU 溫度 `>= 75 C` | 風扇速度設為 `70%` |
| 其他情況 | 風扇速度設為 `40%` |

### BMC Reporting

若 `ERROR_STATUS != 0`，BIOS 會將錯誤狀態回報給 BMC，並解碼顯示錯誤原因，例如：

- CPU error
- Memory error
- PCIe error
- Temperature warning
- Temperature critical error
- Fan failure

若沒有錯誤，則回報系統健康狀態正常。

### Final Boot Check

最後會確認 CPU、memory、PCIe、fan 是否皆正常，且沒有 critical error。

- 若所有條件皆通過，設定 `POST_BOOT_READY = 0x80`
- 若任一 critical 條件失敗，設定 `POST_BOOT_FAIL = 0xFF`

## 內建測試情境

目前程式內建 6 個測試情境：

| Scenario | 說明 | 結果 |
| --- | --- | --- |
| `Normal Boot` | 正常開機 | PASS |
| `Thermal Warning Boot` | CPU 溫度 82 C，有警告但仍可開機 | PASS |
| `Critical Temperature Boot Failure` | CPU 溫度 95 C | FAIL |
| `Memory Initialization Failure` | Memory 不存在 | FAIL |
| `PCIe Link Failure` | PCIe link training 失敗 | FAIL |
| `Fan Failure` | 風扇未運轉 | FAIL |
