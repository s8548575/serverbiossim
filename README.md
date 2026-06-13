# 模擬伺服器開機時 BIOS 會做的 POST 流程：
1.Power on
2.CPU 初始化
3.Memory 初始化 / DDR training
4.PCIe 裝置偵測與 link training
5.CPU 溫度檢查
6.風扇控制
7.向 BMC 回報狀態
8.最後判斷是否可以交給 bootloader / OS loader

它不是真正的BIOS，而是用C struct + bit flag 模擬硬體暫存器狀態。

**核心資料結構**

SERVER_BIOS_REG 模擬BIOS register map，包含：
POST_CODE：目前 POST 階段，例如 0x10, 0x20, 0x80, 0xFF
CPU_STATUS：CPU 是否存在、是否初始化完成
MEMORY_STATUS：記憶體是否存在、training 是否完成
PCIE_STATUS：PCIe 裝置是否存在、link 是否 up
FAN_STATUS：風扇是否存在、是否運轉、是否故障
CPU_TEMP：CPU 溫度
FAN_SPEED：風扇轉速百分比
ERROR_STATUS：錯誤 bit mask
BIOS_EVENT_LOG：事件紀錄 bit mask
BIOS_TEST_SCENARIO 則是測試情境，例如 CPU 是否存在、記憶體是否存在、溫度是多少。

**各階段邏輯**

CPU初始化在 (line 175)，檢查 CPU_PRESENT_BIT，沒有 CPU 就設 ERR_CPU_NOT_FOUND_BIT；成功則設 CPU_INIT_DONE_BIT 和事件 log。
Memory初始化在 (line 196)，檢查 memory present，成功後模擬 DDR training，並設 MEMORY_TRAINING_DONE_BIT。
PCIe 初始化在 (line 224)，檢查 PCIe device，再檢查 link up。任何一個失敗都設 ERR_PCIE_LINK_FAIL_BIT。
Thermal check 在(line 253):
< 75 C：正常
75 C ~ 89 C：warning，設 ERR_TEMP_WARNING_BIT
>= 90 C：critical，設 ERR_TEMP_CRITICAL_BIT
Fan control 在 (line 281):
沒有風扇或風扇沒轉：設 fan fail
溫度 >= 90：風扇 100%
溫度 >= 75：風扇 70%
其他：風扇 40%
BMC回報在(line 317)：如果 ERROR_STATUS != 0，就把各錯誤解碼印出來，例如 memory error、PCIe error、fan failure 等。
最後boot判斷在(line 360)：必須 CPU、memory、PCIe、fan 都 OK，且沒有critical error，才會設 POST_BOOT_READY = 0x80。
否則設 POST_BOOT_FAIL = 0xFF。
目前內建 6 個測試情境:
Normal Boot：正常開機，PASS
Thermal Warning Boot：溫度 82 C，有警告但仍 PASS
Critical Temperature Boot Failure：溫度 95 C，FAIL
Memory Initialization Failure：記憶體不存在，FAIL
PCIe Link Failure：PCIe link 沒起來，FAIL
Fan Failure：風扇沒轉，FAIL
