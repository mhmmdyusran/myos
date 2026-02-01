# Building MYOS

This document provides detailed instructions for building MYOS from source.

## System Requirements

### Minimum Requirements
- Linux, macOS, or Windows with WSL/Cygwin
- 256MB free disk space
- Build tools (see below)

### Recommended
- Linux (Ubuntu 20.04 LTS or later recommended)
- 1GB free disk space
- Modern multi-core processor

## Installing Dependencies

### Ubuntu/Debian

```bash
# Update package list
sudo apt-get update

# Install build essentials
sudo apt-get install -y build-essential

# Install assembler
sudo apt-get install -y nasm

# Install bootloader tools
sudo apt-get install -y grub-common grub-pc-bin

# Install ISO tools
sudo apt-get install -y xorriso genisoimage

# Optional: Install emulator
sudo apt-get install -y qemu-system-x86
```

**One-liner for all dependencies:**
```bash
sudo apt-get install -y build-essential nasm grub-common grub-pc-bin xorriso qemu-system-x86
```

### Fedora/RHEL/CentOS

```bash
# Install development tools
sudo dnf install -y gcc nasm make binutils

# Install bootloader tools
sudo dnf install -y grub2-tools

# Install ISO tools
sudo dnf install -y xorriso

# Optional: Install emulator
sudo dnf install -y qemu-system-x86
```

### macOS

Using Homebrew:

```bash
# Install development tools (if not already installed)
xcode-select --install

# Install cross-compiler toolchain
brew install nasm

# Install bootloader tools
brew install grub

# Install ISO tools
brew install xorriso

# Optional: Install emulator
brew install qemu
```

### Windows

#### Using WSL (Windows Subsystem for Linux)

1. Enable WSL2:
   ```powershell
   wsl --install
   ```

2. Install Ubuntu from Microsoft Store

3. Open Ubuntu terminal and follow Linux instructions above

#### Using Cygwin

1. Download and run Cygwin installer from https://cygwin.com/install.html
2. Select these packages during installation:
   - `gcc-core`
   - `make`
   - `nasm`
   - `binutils`
   - `xorriso`

## Building

### Basic Build

```bash
cd /path/to/myos

# Build the kernel and ISO
make

# Expected output:
# nasm -f elf32 boot/multiboot.asm -o build/multiboot.o
# nasm -f elf32 boot/kernel_entry.asm -o build/kernel_entry.o
# ... (compilation messages)
# ISO file created successfully
```

The build process produces:
- `build/kernel.elf` - Standalone kernel executable
- `build/myos.iso` - Bootable ISO image

### Partial Builds

```bash
# Build only the kernel (no ISO)
make build/kernel.elf

# Compile only C source
make $(BUILD)/kernel.o

# Compile only ASM files
nasm -f elf32 boot/multiboot.asm -o build/multiboot.o
```

### Verbose Build

To see all compilation commands:

```bash
make V=1
```

Or modify the Makefile:
```makefile
# Change this line in Makefile:
# $(AS) $(ASFLAGS) $< -o $@
# To:
# $(AS) $(ASFLAGS) -v $< -o $@
```

## Build Configuration

### Modifying Compiler Flags

Edit `Makefile` to change build flags:

```makefile
# For 64-bit build (future work)
CFLAGS = -m64 -ffreestanding ...

# For debugging
CFLAGS += -g -O0

# For optimization
CFLAGS += -O2
```

### Custom Build Directory

```bash
# Change BUILD variable
make BUILD=bin

# Files will be in bin/ instead of build/
```

## Cleaning

### Remove Build Artifacts

```bash
# Clean object files and executables
make clean

# Full clean (removes everything including ISO)
make clean
rm build/myos.iso
```

### Clean Specific Files

```bash
# Clean only C objects
rm build/*.o

# Clean only ASM objects
rm build/multiboot.o build/kernel_entry.o arch/x86/*.o

# Rebuild specific module
make clean
make build/screen.o
```

## Build Troubleshooting

### Problem: `nasm: command not found`

**Solution:** Install NASM
```bash
# Ubuntu/Debian
sudo apt-get install nasm

# macOS
brew install nasm

# Fedora
sudo dnf install nasm
```

### Problem: `gcc: error: unrecognized command-line option '-m32'`

**Solution:** Install 32-bit development libraries

```bash
# Ubuntu/Debian
sudo apt-get install gcc-multilib

# Fedora
sudo dnf install gcc-c++.i686 glibc-devel.i686

# macOS
# Usually requires Xcode
xcode-select --install
```

### Problem: `grub-mkrescue: command not found`

**Solution:** Install GRUB tools
```bash
# Ubuntu/Debian
sudo apt-get install grub-common grub-pc-bin

# Fedora
sudo dnf install grub2-tools

# macOS
brew install grub
```

### Problem: `xorriso: command not found`

**Solution:** Install xorriso
```bash
# Ubuntu/Debian
sudo apt-get install xorriso

# Fedora
sudo dnf install xorriso

# macOS
brew install xorriso
```

### Problem: Build succeeds but QEMU won't boot

**Solution:** Verify the ISO:
```bash
# Check ISO file size (should be > 1MB)
ls -lh build/myos.iso

# Verify ISO contents
isoinfo -l -i build/myos.iso

# Try rebuilding from scratch
make clean
make
```

### Problem: Out of disk space

**Solution:** Clean build artifacts
```bash
make clean
du -sh build/
```

## Testing the Build

### Using QEMU

```bash
# Boot the ISO
qemu-system-i386 -cdrom build/myos.iso

# With more memory
qemu-system-i386 -m 256 -cdrom build/myos.iso

# With networking (optional)
qemu-system-i386 -net user -cdrom build/myos.iso

# With debugging
qemu-system-i386 -cdrom build/myos.iso -s -S
```

### Using Bochs

```bash
# Create Bochs configuration
cat > bochs.conf << 'EOF'
megs: 32
romimage: file=/path/to/bochs/BIOS-bochs-latest
vgaromimage: file=/path/to/bochs/VGABIOS-elpin-latest
cdrom: dev=/dev/cdrom, status=inserted
boot: cdrom
display_library: x
EOF

bochs -f bochs.conf
```

### Using VirtualBox

1. Create new VM:
   - Type: Other
   - Version: Other/Unknown
   - Memory: 256 MB
   - Hard disk: None needed

2. Mount ISO:
   - Settings → Storage
   - Add optical drive
   - Select `build/myos.iso`

3. Boot VM

## Advanced Build Options

### Compiling with Debug Symbols

```bash
# Add debug symbols to Makefile
CFLAGS += -g -O0

make clean
make
```

Then use GDB:
```bash
qemu-system-i386 -cdrom build/myos.iso -s -S &
gdb -ex "file build/kernel.elf" -ex "target remote localhost:1234"
```

### Linking Without ISO

For testing without bootloader:

```bash
# In Makefile, link directly to kernel.elf
i686-elf-ld $(LDFLAGS) $(OBJS) -o kernel.elf

# Boot with QEMU
qemu-system-i386 -kernel kernel.elf
```

### Static Analysis

```bash
# Using cppcheck
cppcheck kernel/ arch/ boot/

# Using splint (if available)
splint -weak kernel/*.c
```

## Environment Variables

### Custom Tools

```bash
# Use specific compiler version
CC=gcc-9 make

# Use custom NASM
AS=nasm-2.15 make

# Use custom linker
LD=/path/to/custom/ld make
```

### Build Verbosity

```bash
# Show all commands
make VERBOSE=1

# Show compilation flags
make CFLAGS="$(CFLAGS) -v"
```

## Performance

### Faster Parallel Build

```bash
# Use all CPU cores
make -j$(nproc)

# Use specific number of jobs
make -j4
```

### Incremental Build

The build system automatically tracks dependencies. Only modified files recompile:

```bash
# Modify one file
echo "" >> kernel/screen.c

# Build again - only screen.c and final link regenerate
make
```

## Continuous Integration

### Example GitHub Actions

Create `.github/workflows/build.yml`:

```yaml
name: Build

on: [push, pull_request]

jobs:
  build:
    runs-on: ubuntu-latest
    steps:
      - uses: actions/checkout@v2
      - name: Install dependencies
        run: |
          sudo apt-get update
          sudo apt-get install -y build-essential nasm grub-common grub-pc-bin xorriso
      - name: Build
        run: make
      - name: Upload artifact
        uses: actions/upload-artifact@v2
        with:
          name: myos.iso
          path: build/myos.iso
```

## Build Optimization Tips

1. **Parallel Compilation**
   ```bash
   make -j$(nproc)
   ```

2. **Use ccache**
   ```bash
   # Wrapper for faster recompilation
   CC="ccache gcc" make
   ```

3. **Minimize Rebuilds**
   - Only edit necessary files
   - Use header guards properly
   - Avoid circular dependencies

## Documentation Generation

### Generate Assembly Listings

```bash
# Disassemble kernel
objdump -d build/kernel.elf > kernel.asm

# Disassemble with source
objdump -S build/kernel.elf > kernel_src.asm
```

### Generate Symbol Table

```bash
# List all symbols
nm build/kernel.elf | sort

# Save to file
nm build/kernel.elf | sort > symbols.txt
```

## Troubleshooting Build Issues

### Check Build Environment

```bash
# Verify tools
which gcc nasm ld grub-mkrescue xorriso

# Check versions
gcc --version
nasm --version
ld --version

# Verify 32-bit support
echo 'int main() { return 0; }' | gcc -m32 -x c -
```

### Debug Makefile

```bash
# Print Makefile variables
make print-CFLAGS
make print-LDFLAGS

# Add to Makefile:
# print-%: ; @echo $* = $($*)
```

### Verbose Linking

```bash
# Show linker details
ld -v $(LDFLAGS) $(OBJS) -o kernel.elf
```

---

For additional help, see [README.md](README.md) and [CONTRIBUTING.md](CONTRIBUTING.md).
