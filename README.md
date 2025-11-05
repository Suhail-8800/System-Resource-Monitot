# System Resource Monitor (C)


A lightweight and efficient **System Resource Monitor** built in **C** that displays **CPU**, **Memory**, and **Disk usage** in real-time.
It runs directly in your terminal and auto-refreshes every 2 seconds for live system tracking.

---

## Features

1. Real-time **CPU Usage** tracking
2. **Memory (RAM)** usage in MB
3. **Disk usage** in GB
4. **Auto-refresh every 2 seconds**
5. Cross-platform support (**Windows** & **Linux**)
6. Clean console output with **auto-clear screen**

---

##  Technologies Used

| Component                | Description                 |
| ------------------------ | --------------------------- |
|    **Language**          | C                           |
|    **Compiler**          | GCC (MinGW-w64 for Windows) |
|    **IDE / Editor**      | Visual Studio Code          |
|     **OS Compatibility** | Windows & Linux             |

---

##  Project Structure

```
System-Resource-Monitor/
│
├── main.c        # Core source code
├── README.md     # Documentation
└── monitor.exe   # Compiled executable (Windows only)
```

---

## 🧩 How to Run the Project

###  Prerequisites

* Installed **GCC Compiler**
* Installed **VS Code** or any terminal
* Basic understanding of C compilation commands

###  Steps to Execute

1. **Clone the repository**

   ```bash
   git clone https://github.com/Suhail-8800/System-Resource-Monitor.git
   cd System-Resource-Monitor
   ```

2. **Compile the program**

   ```bash
   gcc main.c -o monitor.exe
   ```

3. **Run the executable**

   ```bash
   ./monitor.exe
   ```

---

## 🖥️ Example Output

```
=== System Resource Monitor (C) ===
Time: Wed Nov 05 22:20:58 2025
------------------------------------
CPU Usage     : 20.32%
Memory Usage  : 6970.70 MB / 8035.21 MB (86.75%)
Disk Usage    : 129.40 GB / 139.83 GB (92.54%)
------------------------------------
Updating every 2 seconds...
```

---

## 🧠 Learning Highlights

* Implemented **real-time resource monitoring** using C
* Used **Windows API** and **Linux system calls** for hardware data
* Explored **memory management, system information, and file stats**
* Gained deeper understanding of **C system-level programming**

---

## 🧑‍💻 Author

**Suhail Rajput**
📧 [suhailrajput325@gmail.com](mailto:suhailrajput325@gmail.com)
🔗 [LinkedIn](https://www.linkedin.com/in/suhail-rajput-64158722b/)
💻 [GitHub](https://github.com/Suhail-8800)

---

##  Future Enhancements

*  Add **graphical dashboard** (using ncurses or GTK)
*  Log system stats to a CSV file
*  Add **network usage** statistics
*  Integrate **alert system** for high resource usage

---

## 💡 Inspiration

This project was created to explore **low-level system programming** and understand how operating systems handle resource management.
It’s a great starting point for anyone learning **C for system-level development**!

---

⭐ If you like this project, consider giving it a **star** on GitHub!
Every ⭐ motivates me to build more open-source projects 🚀
