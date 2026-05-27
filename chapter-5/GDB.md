## GDB CHEATSHEET ##


## Command ##
``
gdb -i=mi executable
``
## 1. Save your GDB commands

If you want to save all the commands you typed (breakpoints, displays, etc.), you can **write them to a file**:

```gdb
(gdb) save gdb_commands.txt
```

Or more commonly:

```gdb
(gdb) set logging on
(gdb) set logging file my_gdb_session.txt
```

* Everything printed in GDB (including `display` output) is saved.
* `set logging off` stops logging.

---

## 2. Save breakpoints and watchpoints

You can **dump all breakpoints** to a file:

```gdb
(gdb) save breakpoints my_breakpoints.txt
```

Then later, reload them:

```gdb
(gdb) source my_breakpoints.txt
```

---

## 3. Save the exact commands to recreate a session

Many people write a **GDB script**:

```gdb
# gdb_script.txt
file ./a.out
break get_token
display token
run
```

Then run GDB with it:

```bash
gdb -x gdb_script.txt
```

---

## 4. Saving program state (memory, registers, etc.)

GDB **cannot fully save the execution state** to resume later in the same way as hibernating a program. However:

* You **can dump memory** and variables with `dump` commands:

```gdb
(gdb) dump memory mem.bin 0x555555558000 0x555555559000
```

* Then later, you can inspect it in a new session.

For full checkpointing, you’d need a tool like **CRIU** (Checkpoint/Restore In Userspace) on Linux.

---

### ✅ Recommended for you

Since you’re stepping through the K&R parser:

1. Use `set logging on` to save the **step-by-step output**.
2. Save breakpoints and displays using `save breakpoints` and `display`.
3. Optionally, write a small **GDB script** to reload your usual setup.

---


