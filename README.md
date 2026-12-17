# First_driver

# My First Linux Kernel Driver (`hello.ko`)

I built this minimal Linux Loadable Kernel Module (LKM) on **Parrot OS** as my first hands-on step into **Kernel Mode (Ring 0)** programming and exploit research—after starting my journey analyzing Windows BSOD crash dumps (`ngciso` / WinDbg) and wanting to understand how drivers work from the inside.

---

## 🛠️ Step 1: Installing Build Tools & Kernel Headers

```bash
sudo apt update && sudo apt install -y build-essential linux-headers-\$(uname -r)
```

**What this command does:**
- `sudo` — Runs the command as `root` (Administrator).
- `apt update` — Refreshes Parrot OS's local list of available software packages.
- `&&` — Runs the next command *only if* `apt update` succeeds.
- `apt install -y` — Installs packages without asking for `Y/n` confirmation.
- `build-essential` — Installs the C compiler (`gcc`) and build tool (`make`).
- `linux-headers-$(uname -r)` — Finds my exact running kernel version (`uname -r`) and downloads its matching C header files so the kernel accepts my compiled module.

---

## 💻 Step 2: Source Code (`hello.c`)

```c
#include <linux/init.h>    // Provides __init and __exit macros
#include <linux/module.h>  // Core header for loadable kernel modules (.ko)
#include <linux/kernel.h>  // Provides printk() and KERN_INFO log level

MODULE_LICENSE("GPL");     // Prevents kernel taint and unlocks GPL symbols
MODULE_AUTHOR("Learner");
MODULE_DESCRIPTION("My First Linux Kernel Driver");

// Runs when insmod loads the driver into Ring 0
static int __init hello_init(void) {
    printk(KERN_INFO "FIRST_DRIVER: Hello World from the Linux Kernel!\n");
    return 0; // 0 = success
}

// Runs when rmmod unloads the driver from Ring 0
static void __exit hello_exit(void) {
    printk(KERN_INFO "FIRST_DRIVER: Goodbye from the Linux Kernel!\n");
}

module_init(hello_init); // Registers start function
module_exit(hello_exit); // Registers cleanup function
```

---

## ⚙️ Step 3: Build Recipe (`Makefile`)

```makefile
obj-m += hello.o

all:
	make -C /lib/modules/\((shell uname -r)/build M=\)(PWD) modules

clean:
	make -C /lib/modules/\((shell uname -r)/build M=\)(PWD) clean
```

**How `make`, `Makefile`, and `gcc` work together:**
- `Makefile` is the text recipe (must use capital `M` and real `Tab` indents).
- `make` reads the `Makefile` and jumps (`-C`) into the kernel's `kbuild` directory.
- `gcc` (`CC [M]`) compiles `hello.c` into `hello.ko` (the loadable driver) plus temporary build files (`hello.o`, `hello.mod.c`, `Module.symvers`).
- `make clean` deletes all temporary build files.

---

## 🚀 Step 4: Loading, Checking Logs & Unloading

```bash
# 1. Compile hello.c into hello.ko
make

# 2. Clear old bootup logs from the kernel ring buffer (optional)
sudo dmesg -C

# 3. Insert the driver into live Kernel RAM (Ring 0)
sudo insmod hello.ko

# 4. Verify the driver is currently loaded in memory
lsmod | grep hello

# 5. Read the kernel log and filter only my driver's lines
sudo dmesg | grep FIRST_DRIVER

# 6. Unload the driver cleanly and check the goodbye log
sudo rmmod hello
sudo dmesg | grep FIRST_DRIVER
```

**Why `| grep FIRST_DRIVER` is needed:**
`dmesg` dumps the entire shared kernel logbook in RAM (bootup hardware checks, Wi-Fi `rtw89_8852be`, sleep/suspend events). The pipe (`|`) sends all that output into `grep`, which filters out everything except lines containing `FIRST_DRIVER`.

---

## 🐛 Real Errors I Hit & Fixed While Building This

1. **`missing separator. Stop.` & `Makefile: No such file or directory`**
   - **Cause:** Named the file lowercase `makefile` and added a space in `obj -m`.
   - **Fix:** Renamed to capital `Makefile` (`mv makefile Makefile`) and used real `Tab` indentation.
2. **`MODULE_LINUX`, `_init`, and `_exit` Compiler Errors**
   - **Cause:** Typo in `MODULE_LICENSE` and used single underscores instead of double underscores (`__init` / `__exit`).
   - **Fix:** Read exact line numbers reported by `CC [M] hello.o` and fixed the macro names.

---

## 🧠 Architecture Notes I Learned
- **Ring 3 (User Mode) vs. Ring 0 (Kernel Mode):** Drivers run directly in Ring 0 alongside the OS kernel, not Ring 1 or Ring 2.
- **User RAM (`0x0000...`) vs. Kernel RAM (`0xFFFF...`):** Both sit on the same physical RAM stick, separated by CPU page tables (`CR3`) and hardware privilege walls.
- **Next Milestone:** Build `/dev/my_driver` to pass data across the Ring 3 ↔ Ring 0 boundary (`copy_from_user`) and study buffer overflows.
