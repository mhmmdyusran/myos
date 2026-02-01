# Contributing to MYOS

Thank you for your interest in contributing to MYOS! This document provides guidelines and instructions for contributing.

## Code of Conduct

- Be respectful and constructive
- Focus on code quality and learning
- Help others understand and learn from the code

## How to Contribute

### 1. Fork and Clone

```bash
git clone https://github.com/yourusername/myos.git
cd myos
```

### 2. Create a Feature Branch

```bash
git checkout -b feature/your-feature-name
# or for bug fixes:
git checkout -b fix/your-bug-fix
```

### 3. Make Your Changes

Follow the coding standards (see below) and ensure your changes are well-documented.

### 4. Test Your Changes

```bash
make clean
make
qemu-system-i386 -cdrom build/myos.iso
```

### 5. Commit and Push

```bash
git add .
git commit -m "Description of changes"
git push origin feature/your-feature-name
```

### 6. Create a Pull Request

Submit a pull request with:
- Clear description of changes
- Motivation and context
- Any related issues

## Coding Standards

### C Code Style

1. **Function Documentation**
   ```c
   /**
    * Brief description of what the function does.
    * 
    * Longer description if needed, explaining the algorithm,
    * side effects, or important details.
    * 
    * @param param1 Description of first parameter
    * @param param2 Description of second parameter
    * @return Description of return value
    */
   int function_name(int param1, const char* param2) {
       // Implementation
   }
   ```

2. **Naming Conventions**
   - Functions: `snake_case` (e.g., `screen_putc`)
   - Variables: `snake_case` (e.g., `cursor_pos`)
   - Constants: `UPPER_SNAKE_CASE` (e.g., `VGA_WIDTH`)
   - Macros: `UPPER_SNAKE_CASE` (e.g., `CMD_BUF_SIZE`)
   - Structs/Types: `snake_case` (e.g., `struct idt_entry`)

3. **Formatting**
   - 4-space indentation
   - Max line length: 100 characters (soft limit)
   - Use `void` for functions with no parameters
   - Braces on same line (K&R style)

4. **Comments**
   - Use English for all comments
   - Explain WHY, not just WHAT
   - Inline comments should be clear and concise
   - Use `/**/` for multi-line comments

### Assembly Code Style

1. **Structure**
   ```asm
   ; descriptive_function.asm - Brief description
   ;
   ; Longer description of what this code does
   
   BITS 32
   GLOBAL function_name
   EXTERN external_function
   
   ; Function description
   ; Describes parameters if any
   function_name:
       ; Implementation with clear comments
   ```

2. **Comments**
   - Use `;` for assembly comments
   - Comment every logical section
   - Explain register usage
   - Document the return state

3. **Formatting**
   - Proper indentation for code
   - Consistent spacing
   - Clear instruction mnemonics

### Linker Script Style

- Document sections clearly
- Explain memory layout
- Comment PHDR definitions
- Use consistent formatting

## Types of Contributions

### Bug Reports
- Use the issue tracker
- Include reproduction steps
- Provide system information
- Attach relevant logs or output

### Feature Requests
- Clearly describe the feature
- Explain the use case
- Consider implementation approach
- Discuss potential challenges

### Documentation
- Update README.md for user-facing changes
- Add inline code comments
- Create examples if applicable
- Fix typos and improve clarity

### Code Improvements
- Performance optimizations
- Code cleanup and refactoring
- Better error handling
- Additional test coverage

## Project Structure Conventions

When adding new code:

1. **New Commands**
   - Place in `kernel/shell/commands/`
   - Add header in `commands.h`
   - Register in `cmd_table.c`
   - Add documentation

2. **New Drivers/Subsystems**
   - Create appropriate directory under `kernel/`
   - Follow existing naming conventions
   - Include both `.c` and `.h` files
   - Update Makefile

3. **Architecture-Specific Code**
   - Place in `arch/x86/`
   - Use `.asm` extension
   - Include clear documentation
   - Update linker script if needed

## Documentation Guidelines

### Code Comments

```c
/* Good - explains the purpose */
if (cursor > prompt_base) {
    cursor--;  /* Move back one position */
    update_hw_cursor();
}

/* Avoid - states the obvious */
cursor--;  /* Decrement cursor */
```

### Function Documentation

```c
/**
 * Brief one-line summary (up to 100 chars).
 * 
 * Detailed description of what the function does,
 * including:
 * - Main purpose
 * - Algorithm if non-obvious
 * - Side effects
 * - Assumptions
 * 
 * @param arg1 Description of first argument
 * @param arg2 Description of second argument
 * @return What is returned and why
 */
```

### Header Files

Include guards and brief file descriptions:
```c
#pragma once

/**
 * module.h - Brief module description
 * 
 * Longer description of what this module provides
 * and its responsibilities.
 */

/* Declarations */
```

## Testing Checklist

Before submitting a pull request:

- [ ] Code compiles without warnings
- [ ] Changes tested on QEMU
- [ ] No new compiler warnings introduced
- [ ] Documentation updated
- [ ] Comments are clear and in English
- [ ] Code follows style guidelines
- [ ] Related issues referenced
- [ ] Commit messages are descriptive

## Build and Test

```bash
# Clean build
make clean
make

# Test in QEMU
qemu-system-i386 -cdrom build/myos.iso

# Compile only (no ISO)
make kernel.elf
```

## Debugging Tips

### Enable Verbose Output
Modify Makefile to add debugging flags:
```makefile
CFLAGS += -g -O0  # Debug symbols, no optimization
```

### Use GDB
```bash
# Terminal 1
qemu-system-i386 -cdrom build/myos.iso -s -S

# Terminal 2
gdb -ex "file build/kernel.elf" -ex "target remote localhost:1234"
```

### Common Issues
- Check linker script alignment
- Verify interrupt vector mapping
- Ensure I/O port addresses are correct
- Check register preservation in interrupt handlers

## Pull Request Process

1. **Before Submitting**
   - Run `make clean && make`
   - Test thoroughly
   - Update documentation
   - Check for style issues

2. **PR Description Should Include**
   - What changes were made
   - Why the changes were needed
   - Any related issues
   - Testing performed

3. **After Submission**
   - Respond to feedback promptly
   - Make requested changes
   - Engage in discussion constructively

## Reporting Security Issues

If you discover a security vulnerability, please email the maintainer directly instead of using the issue tracker.

## License

By contributing, you agree that your contributions will be licensed under the same MIT License as the project.

## Questions?

- Check the README.md
- Review existing code and comments
- Check OSDev.org wiki
- Open a discussion issue

---

Thank you for contributing to MYOS! 🎉
