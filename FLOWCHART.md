# BMS系统程序流程图

## 1. 系统初始化流程

```mermaid
flowchart TD
    A[系统上电] --> B[STM32初始化]
    B --> C[时钟系统初始化]
    C --> D[GPIO初始化]
    D --> E[ADC初始化]
    E --> F[I2C初始化]
    F --> G[USART初始化]
    G --> H[TIM2初始化]
    H --> I[各模块初始化]
    I --> J[OLED显示初始化界面]
    J --> K[进入主循环]
```

## 2. 主程序循环流程

```mermaid
flowchart TD
    A[开始主循环] --> B[数据采集与滤波]
    B --> C[获取电池电压]
    C --> D[获取充放电电流]
    D --> E[获取电池温度]
    E --> F[更新SOC值]
    F --> G[检测异常状态]
    G --> H[更新OLED显示]
    H --> I[串口调试输出]
    I --> J[均衡控制预留接口]
    J --> K[延时100ms]
    K --> A
```

## 3. 数据采集与滤波流程

```mermaid
flowchart TD
    A[开始数据采集] --> B[ADC扫描转换]
    B --> C[DMA数据传输]
    C --> D[数据存入AD_Value数组]
    D --> E[滑动平均滤波]
    E --> F[数据存入AD_Filtered数组]
    F --> G[物理量转换]
    G --> H[返回采集结果]
```

## 4. SOC估算流程

```mermaid
flowchart TD
    A[开始SOC更新] --> B[获取当前时间]
    B --> C[计算时间间隔]
    C --> D[获取电流值]
    D --> E[获取温度值]
    E --> F[计算充放电效率]
    F --> G[判断电流方向]
    G --> H[计算SOC变化量]
    H --> I[更新SOC值]
    I --> J[SOC边界限制]
    J --> K[返回SOC值]
```

## 5. 异常检测与报警流程

```mermaid
flowchart TD
    A[开始异常检测] --> B[获取电池电压]
    B --> C[检查过充]
    C --> D[检查过放]
    D --> E[获取电池温度]
    E --> F[检查过温]
    F --> G[检查低温]
    G --> H{是否有异常?}
    H -->|是| I[触发声光报警]
    H -->|否| J[关闭声光报警]
    I --> K[更新错误标志]
    J --> L[清除错误标志]
    K --> M[返回错误状态]
    L --> M
```

## 6. OLED显示流程

```mermaid
flowchart TD
    A[开始显示更新] --> B[清屏]
    B --> C[显示电池电压]
    C --> D[显示充放电电流]
    D --> E[显示电池温度]
    E --> F[显示SOC值]
    F --> G{是否有异常?}
    G -->|是| H[显示异常类型]
    G -->|否| I[显示正常状态]
    H --> J[结束显示更新]
    I --> J
```

## 7. 串口调试输出流程

```mermaid
flowchart TD
    A[开始串口输出] --> B{是否到打印时间?}
    B -->|否| C[跳过输出]
    B -->|是| D[打印电池电压]
    D --> E[打印充放电电流]
    E --> F[打印电池温度]
    F --> G[打印SOC值]
    G --> H[打印错误标志]
    H --> I[更新打印时间]
    I --> J[结束串口输出]
    C --> J
```

## 8. 程序模块关系图

```mermaid
flowchart TD
    subgraph 主程序
        A[main.c] --> B[主循环]
    end

    subgraph 数据采集模块
        C[AD.c] --> D[ADC初始化]
        C --> E[数据滤波]
        C --> F[物理量转换]
    end

    subgraph SOC估算模块
        G[SOC.c] --> H[安时积分]
        G --> I[温度补偿]
        G --> J[电流方向判断]
    end

    subgraph 显示模块
        K[OLED.c] --> L[I2C通信]
        K --> M[状态显示]
        K --> N[异常显示]
    end

    subgraph 报警模块
        O[Alarm.c] --> P[异常检测]
        O --> Q[声光报警]
    end

    subgraph 均衡模块
        R[Balance.c] --> S[均衡控制]
    end

    subgraph 串口模块
        T[UART.c] --> U[串口初始化]
        T --> V[调试输出]
    end

    B --> D
    B --> E
    B --> F
    B --> H
    B --> L
    B --> P
    B --> S
    B --> V

    F --> H
    F --> P
    F --> M
    F --> V

    H --> M
    H --> V

    P --> Q
    P --> N
    P --> V
```

## 9. 软件架构层次

```mermaid
flowchart TD
    subgraph 应用层
        A[main.c] --> B[主程序逻辑]
        B --> C[用户界面]
    end

    subgraph 功能模块层
        D[AD.c] --> E[数据采集]
        F[SOC.c] --> G[SOC估算]
        H[OLED.c] --> I[显示控制]
        J[Alarm.c] --> K[异常保护]
        L[Balance.c] --> M[均衡控制]
        N[UART.c] --> O[串口通信]
    end

    subgraph 硬件抽象层
        P[stm32f10x_gpio.c] --> Q[GPIO控制]
        R[stm32f10x_adc.c] --> S[ADC控制]
        T[stm32f10x_i2c.c] --> U[I2C控制]
        V[stm32f10x_usart.c] --> W[USART控制]
        X[stm32f10x_tim.c] --> Y[TIM控制]
    end

    subgraph 底层驱动
        Z[startup_stm32f10x_md.s] --> AA[启动代码]
        BB[system_stm32f10x.c] --> CC[系统时钟]
    end

    C --> E
    C --> G
    C --> I
    C --> K
    C --> M
    C --> O

    E --> Q
    E --> S
    G --> S
    G --> Y
    I --> U
    I --> Q
    K --> Q
    M --> Q
    O --> W

    Q --> AA
    S --> AA
    U --> AA
    W --> AA
    Y --> AA
    AA --> CC
```

## 10. 系统工作时序图

```mermaid
sequenceDiagram
    participant Main as 主程序
    participant AD as 数据采集模块
    participant SOC as SOC估算模块
    participant OLED as 显示模块
    participant Alarm as 报警模块
    participant UART as 串口模块

    Main->>AD: 数据采集与滤波
    AD-->>Main: 返回电池电压、电流、温度
    Main->>SOC: 更新SOC值
    SOC-->>Main: 返回当前SOC值
    Main->>Alarm: 检测异常状态
    Alarm-->>Main: 返回错误标志
    Main->>OLED: 更新显示
    Main->>UART: 串口调试输出
    Main->>Main: 延时100ms
    Main->>AD: 数据采集与滤波
    Note over Main: 循环执行
```

## 11. 异常处理流程

```mermaid
flowchart TD
    A[检测到异常] --> B[触发声光报警]
    B --> C[OLED显示异常类型]
    C --> D[串口输出异常信息]
    D --> E[等待异常解除]
    E --> F{异常是否解除?}
    F -->|否| E
    F -->|是| G[停止声光报警]
    G --> H[OLED显示正常状态]
    H --> I[串口输出正常信息]
    I --> J[返回正常状态]
```

## 12. 程序执行时间分析

| 模块名称 | 执行时间(ms) | 占比(%) |
|---------|-------------|--------|
| 数据采集与滤波 | 1 | 1% |
| SOC更新 | 1 | 1% |
| 异常检测 | 1 | 1% |
| OLED显示 | 5 | 5% |
| 串口输出 | 5 | 5% |
| 延时 | 87 | 87% |
| **总计** | **100** | **100%** |

## 13. 内存使用分析

| 内存区域 | 大小(KB) | 用途 |
|---------|---------|------|
| FLASH | 16 | 程序代码 |
| RAM | 2 | 全局变量、栈空间 |
| EEPROM | 0 | 无使用（预留） |

## 14. 程序优化方向

1. **代码优化**：
   - 减少全局变量使用
   - 优化循环结构
   - 减少函数调用开销

2. **算法优化**：
   - 改进SOC估算算法，如引入卡尔曼滤波
   - 优化数据滤波算法
   - 改进温度补偿模型

3. **功能扩展**：
   - 添加主动均衡功能
   - 增加通信接口（CAN、RS485等）
   - 添加数据存储功能

4. **性能优化**：
   - 提高数据采集频率
   - 减少OLED显示刷新时间
   - 优化中断处理

## 15. 调试与故障排查流程

```mermaid
flowchart TD
    A[系统故障] --> B[检查硬件连接]
    B --> C[检查电源]
    C --> D[检查传感器]
    D --> E[串口调试输出]
    E --> F[分析采集数据]
    F --> G[定位故障模块]
    G --> H[检查代码逻辑]
    H --> I[修复故障]
    I --> J[验证修复结果]
    J --> K[系统恢复正常]
```

---

*本程序流程图仅供参考，实际程序运行时可能会有所不同。*
