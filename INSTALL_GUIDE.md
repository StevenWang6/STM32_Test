# STM32 开发环境完整安装指南

由于网络连接问题，ARM GCC 工具链安装遇到困难。以下是多种解决方案：

## 📦 当前环境状态

✅ **已完成**：
- 项目目录结构 (`~/stm32-dev/`)
- 示例项目 (LED 闪烁)
- Makefile 构建系统
- 链接器脚本和启动代码
- 环境配置脚本

❌ **未完成**：
- ARM GCC 工具链 (关键组件)
- 硬件烧录工具 (可选)

## 🔧 解决方案选择

### 方案 A：使用 Docker（推荐，网络要求低）
```bash
cd ~/stm32-dev
# 1. 构建 Docker 镜像（只需一次）
./docker-helper.sh build

# 2. 运行开发环境
./docker-helper.sh run

# 3. 在容器内开发
cd /workspace/projects/blink
make all
```

**优点**：
- 包含所有工具
- 环境隔离
- 一次构建，多次使用

### 方案 B：手动安装 ARM GCC

#### 步骤 1：下载工具链
从以下地址下载（选择任一）：
1. **官方源**：https://developer.arm.com/downloads/-/arm-gnu-toolchain-downloads
   - 选择：`ARM GNU Toolchain - AArch32 bare-metal target (arm-none-eabi)`
   - 版本：13.2.Rel1 或更高

2. **国内镜像**（如果官方慢）：
   - 清华镜像：https://mirrors.tuna.tsinghua.edu.cn/armbian-releases/_toolchains/
   - 中科大镜像：https://mirrors.ustc.edu.cn/armbian-releases/_toolchains/

#### 步骤 2：安装
```bash
# 解压到工具目录
cd ~/stm32-dev/tools
tar -xf arm-gnu-toolchain-*.tar.xz

# 重命名（如果需要）
mv arm-gnu-toolchain-* arm-gnu-toolchain

# 测试安装
~/stm32-dev/tools/arm-gnu-toolchain/bin/arm-none-eabi-gcc --version
```

#### 步骤 3：配置环境
```bash
source ~/stm32-dev/setup.sh
```

### 方案 C：使用 apt 安装（如果网络正常）
```bash
# 更新包列表
sudo apt update

# 安装 ARM GCC
sudo apt install -y gcc-arm-none-eabi

# 安装其他工具
sudo apt install -y openocd stlink-tools cmake ninja-build

# 验证安装
arm-none-eabi-gcc --version
```

### 方案 D：使用 PlatformIO（最简单）
```bash
# 安装 PlatformIO
pipx install platformio

# 创建项目
cd ~/stm32-dev
pio init --board bluepill_f103c8

# 编译
pio run

# 上传（需要硬件）
pio run --target upload
```

## 🚀 立即开始开发

即使没有 ARM GCC，你也可以：

### 1. 学习项目结构
```bash
cd ~/stm32-dev
tree projects/blink/
```

### 2. 审查代码
```bash
cat ~/stm32-dev/projects/blink/src/main.c
cat ~/stm32-dev/projects/blink/Makefile
```

### 3. 理解构建流程
- `Makefile`：构建配置
- `stm32f103c8t6.ld`：内存布局
- `startup_stm32f103xb.s`：启动代码
- `main.c`：应用程序

### 4. 模拟开发流程
```bash
# 查看构建命令
cd ~/stm32-dev/projects/blink
make -n all
```

## 🔍 验证安装

运行测试脚本：
```bash
chmod +x ~/stm32-dev/test-env.sh
~/stm32-dev/test-env.sh
```

## 📞 获取帮助

如果遇到问题：

1. **网络问题**：使用 Docker 方案
2. **权限问题**：使用 `sudo` 或用户空间安装
3. **工具缺失**：检查 `setup.sh` 中的 PATH 配置
4. **构建失败**：检查 ARM GCC 是否在 PATH 中

## 🎯 下一步

一旦 ARM GCC 安装成功：

1. **测试构建**：
   ```bash
   cd ~/stm32-dev/projects/blink
   make clean
   make all
   ```

2. **检查输出**：
   - `build/blink.elf`：可执行文件
   - `build/blink.bin`：二进制文件
   - `build/blink.hex`：HEX 文件

3. **连接硬件**（可选）：
   ```bash
   # 烧录到 STM32
   make flash
   
   # 调试
   make debug
   ```

## 💡 提示

- ARM GCC 工具链约 500MB-1GB，请确保有足够空间
- 如果使用 WSL，USB 设备需要额外配置
- 推荐使用 ST-Link v2 调试器，兼容性好
- 对于学习，可以先在 QEMU 上模拟运行

---
*最后更新：2026-04-22*
*环境：Ubuntu 24.04, WSL*