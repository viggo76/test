# Pomodoro Timer — Design Spec

**Date**: 2026-06-29
**Topic**: C 语言番茄钟 Demo，TDD 方式开发

## Overview

一个终端番茄钟，支持专注/休息循环、历史记录和交互式 TUI。用 Unity 测试框架做 TDD，ANSI 转义序列 + Windows Console API 做界面。

## Build Environment

- GCC 16.1.0 (w64devkit)
- GNU Make 4.4.1
- CMake 4.3.2
- Unity test framework (single `.c` + `.h`, vendored in project)

## Architecture

```
 main.c  (事件循环，组装各模块)
   │
   ├── timer.c/h     (倒计时状态机，纯逻辑)
   ├── session.c/h   (会话类型 + 循环管理，纯逻辑)
   ├── history.c/h   (文本文件读写)
   └── tui.c/h       (ANSI escape + Console API，渲染/输入)
```

核心逻辑 (timer, session, history) 与 UI (tui) 完全分离。核心层可纯 Unity TDD 测试，不依赖终端。

## Component Specs

### timer — 倒计时状态机

状态转换:

```
         start()
IDLE ------------> RUNNING
                     |  pause()
                     v
                  PAUSED
                  |      v
                  |  resume()
                  |      |
                  +------+
  skip() / countdown=0 --> IDLE
```

接口:

| 函数 | 行为 |
|---|---|
| `timer_new(duration_sec)` | 创建，初始剩余=duration，状态=IDLE |
| `timer_start()` | IDLE→RUNNING |
| `timer_tick()` | RUNNING 时递减剩余秒数，到 0 自动→IDLE |
| `timer_pause()` | RUNNING→PAUSED |
| `timer_resume()` | PAUSED→RUNNING |
| `timer_skip()` | 剩余=0，→IDLE |
| `timer_remaining()` | 返回当前剩余秒数 |
| `timer_state()` | 返回 IDLE/RUNNING/PAUSED |

### session — 会话类型与循环

会话类型: `FOCUS` (25min), `SHORT_BREAK` (5min), `LONG_BREAK` (15min)

循环逻辑:

```
FOCUS → SHORT_BREAK → FOCUS → SHORT_BREAK → FOCUS → SHORT_BREAK → FOCUS → LONG_BREAK → 循环
```

每 4 个 FOCUS 后进入 LONG_BREAK。FOCUS 计数器在 FOCUS 会话完成时递增。

接口:

| 函数 | 行为 |
|---|---|
| `session_new()` | 初始 FOCUS，focus_count=0 |
| `session_next()` | 推进到下一阶段，自动判断类型 |
| `session_current_type()` | 返回当前类型 |
| `session_current_duration()` | 返回当前会话预设时长(秒) |
| `session_focus_count()` | 返回已完成 FOCUS 数 |

### history — 文本文件存储

文件格式 (`pomodoro_history.txt`):

```
2026-06-29 15:30:00|FOCUS|1500|1
2026-06-29 15:35:00|SHORT_BREAK|300|1
```

字段: `timestamp|type|duration_seconds|completed`

接口:

| 函数 | 行为 |
|---|---|
| `history_init(filepath)` | 指定历史文件路径 |
| `history_record(type, duration, completed)` | 追加一条记录 |
| `history_list(count, buffer, bufsize)` | 读取最近 count 条，格式化为可显示文本 |

### tui — 终端界面

- 初始化: `SetConsoleMode` 关闭行缓冲和回显，启用 ANSI escape 处理
- 渲染: ANSI escape 清屏、定位光标、彩色输出
- 输入: 非阻塞读取单键
- 颜色: 专注=红色，休息=绿色

界面布局:

```
╔══════════════════════════════╗
║        🍅 Pomodoro         ║
║                            ║
║     ╭──────────────╮       ║
║     │   24:59      │       ║
║     ╰──────────────╯       ║
║                            ║
║  状态: ▶ 专注中...         ║
║  会话: 第 3/4 个番茄       ║
║                            ║
║  [空格] 暂停/继续          ║
║  [s] 跳过                  ║
║  [q] 退出                  ║
║  [h] 查看历史              ║
║                            ║
╚══════════════════════════════╝
```

按键映射: 空格=暂停/继续, s=跳过, q=退出, h=历史

### main — 事件循环

```
init modules → start session → loop:
  render(current state)
  if input ready → dispatch key
  tick timer every 1s
  if timer expired → auto-advance session
```

## TDD Strategy

按模块顺序 TDD:

1. **timer** — 纯逻辑，零依赖，先写测试
2. **session** — 纯逻辑，零依赖
3. **history** — 需要临时文件，测试用 `tmpfile` 或临时路径
4. **tui** — 手动验证（输入/输出依赖终端）
5. **main** — 手动验证（集成）

TDD 循环: Red (写失败测试) → Green (最小实现) → Refactor

## File Layout

```
pomodoro/
├── src/
│   ├── timer.h / timer.c
│   ├── session.h / session.c
│   ├── history.h / history.c
│   ├── tui.h / tui.c
│   └── main.c
├── test/
│   ├── test_timer.c
│   ├── test_session.c
│   ├── test_history.c
│   └── unity.h / unity.c
├── Makefile
└── pomodoro_history.txt  (runtime)
```

## Non-Goals

- 不实现配置持久化（时长用常量）
- 不支持暂停后退出恢复
- 不做音频提醒（终端响铃 `\a` 即可）
- 不做统计图表
