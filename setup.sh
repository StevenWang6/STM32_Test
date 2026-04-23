#!/bin/bash
# STM32 Development Environment Setup Script

set -e

echo "=== STM32 Development Environment Setup ==="

# Check if we're in WSL
if grep -q Microsoft /proc/version; then
    echo "Running in WSL"
    export WSL=1
else
    echo "Running in native Linux"
    export WSL=0
fi

# Create directory structure
mkdir -p ~/stm32-dev/{projects,tools,libs,scripts}

# Add to PATH
export PATH="$HOME/stm32-dev/tools/arm-gnu-toolchain/bin:$PATH"
export STM32_DEV_ROOT="$HOME/stm32-dev"
export PATH="$STM32_DEV_ROOT/scripts:$PATH"

# Check for required tools
echo "Checking required tools..."

check_tool() {
    if command -v $1 >/dev/null 2>&1; then
        echo "✓ $1"
        return 0
    else
        echo "✗ $1 (missing)"
        return 1
    fi
}

# Basic tools
check_tool make
check_tool cmake
check_tool ninja
check_tool python3

# STM32 tools
check_tool openocd
check_tool st-flash
check_tool st-info

# ARM GCC (check if installed via apt or manual)
if command -v arm-none-eabi-gcc >/dev/null 2>&1; then
    echo "✓ ARM GCC (system)"
elif [ -f "$STM32_DEV_ROOT/tools/arm-gnu-toolchain/bin/arm-none-eabi-gcc" ]; then
    echo "✓ ARM GCC (local)"
else
    echo "✗ ARM GCC (missing)"
    echo "To install:"
    echo "  Option 1: sudo apt install gcc-arm-none-eabi"
    echo "  Option 2: Download from https://developer.arm.com/tools-and-software/open-source-software/developer-tools/gnu-toolchain/gnu-rm"
fi

# Python virtual environment
if [ ! -d "$STM32_DEV_ROOT/venv" ]; then
    echo "Creating Python virtual environment..."
    python3 -m venv "$STM32_DEV_ROOT/venv"
fi

source "$STM32_DEV_ROOT/venv/bin/activate"

# Install Python packages
pip install --upgrade pip
pip install pyyaml jinja2

# Create useful scripts
cat > "$STM32_DEV_ROOT/scripts/stm32-build" << 'EOF'
#!/bin/bash
# Build STM32 project

PROJECT_DIR="${1:-.}"
BUILD_DIR="${2:-build}"

cd "$PROJECT_DIR" || exit 1

if [ -f "Makefile" ]; then
    make clean
    make all
elif [ -f "CMakeLists.txt" ]; then
    cmake -B "$BUILD_DIR" -G Ninja
    cmake --build "$BUILD_DIR"
else
    echo "Error: No build system found"
    exit 1
fi
EOF

cat > "$STM32_DEV_ROOT/scripts/stm32-flash" << 'EOF'
#!/bin/bash
# Flash STM32 binary

BIN_FILE="${1:-build/blink.bin}"
ADDR="${2:-0x8000000}"

if [ ! -f "$BIN_FILE" ]; then
    echo "Error: Binary file not found: $BIN_FILE"
    exit 1
fi

echo "Flashing $BIN_FILE to address $ADDR..."
st-flash write "$BIN_FILE" "$ADDR"
EOF

cat > "$STM32_DEV_ROOT/scripts/stm32-debug" << 'EOF'
#!/bin/bash
# Debug STM32 with OpenOCD and GDB

ELF_FILE="${1:-build/blink.elf}"

if [ ! -f "$ELF_FILE" ]; then
    echo "Error: ELF file not found: $ELF_FILE"
    exit 1
fi

# Start OpenOCD in background
openocd -f interface/stlink-v2.cfg -f target/stm32f1x.cfg &
OPENOCD_PID=$!

# Wait for OpenOCD to start
sleep 2

# Start GDB
arm-none-eabi-gdb -ex "target remote localhost:3333" \
                  -ex "monitor reset halt" \
                  -ex "load" \
                  "$ELF_FILE"

# Cleanup
kill $OPENOCD_PID 2>/dev/null
EOF

chmod +x "$STM32_DEV_ROOT/scripts/"*

echo ""
echo "=== Setup Complete ==="
echo ""
echo "To use this environment:"
echo "1. Source the setup script: source ~/stm32-dev/setup.sh"
echo "2. Build a project: stm32-build ~/stm32-dev/projects/blink"
echo "3. Flash to device: stm32-flash ~/stm32-dev/projects/blink/build/blink.bin"
echo "4. Debug: stm32-debug ~/stm32-dev/projects/blink/build/blink.elf"
echo ""
echo "Common STM32 boards:"
echo "  - STM32F103C8T6 (Blue Pill): 64KB FLASH, 20KB RAM"
echo "  - STM32F401CCU6 (Black Pill): 256KB FLASH, 64KB RAM"
echo "  - STM32F411CEU6 (Black Pill): 512KB FLASH, 128KB RAM"
echo ""
echo "Next steps:"
echo "1. Connect ST-Link v2 to your STM32 board"
echo "2. Install ARM GCC toolchain if not already installed"
echo "3. Test with the blink example"