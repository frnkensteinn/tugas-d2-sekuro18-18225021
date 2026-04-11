## Identitas

| | |
|---|---|
| **Nama** | [Ihsan Fadhlih Akbar] |
| **NIM** | [18225021]

---
# Destroyer II — ROS 2 Control System

> Proyek ini merupakan implementasi sistem kontrol dasar untuk Mobile Fortress Destroyer II menggunakan framework ROS 2 (Jazzy). Dibuat sebagai Tugas Day 2, Departemen Programming, Sekuro 18.

---

## Tentang Program

Destroyer II dikendalikan melalui 4 buah node yang masing-masing memiliki peran spesifik dalam pipeline kontrol robot. Seluruh node ditulis dalam **C++** dengan pendekatan **Object-Oriented Programming (OOP)** dan saling berkomunikasi melalui mekanisme publish-subscribe pada ROS 2.

Secara sederhana, ada dua sumber perintah gerak: **mode otomatis** (gerakan acak) dan **mode manual** (input keyboard). Kedua sumber ini disalurkan melalui sebuah node penghubung yang menentukan mana yang aktif, lalu hasilnya diteruskan ke node terakhir yang bertugas menampilkan status pergerakan robot.

---

## Arsitektur Node & Topic

```
┌─────────────────────────┐         ┌──────────────────────────────┐
│  auto_mode_destroyer    │         │   drive_mode_destroyer       │
│  (Publisher - 2Hz)      │         │   (Publisher - Keyboard)     │
└───────────┬─────────────┘         └──────────────┬───────────────┘
            │                                      │
            │ /autonomous_destroyer                │ /drive_destroyer
            │ [geometry_msgs/Twist]                │ [geometry_msgs/Twist]
                     ▼                                                                ▼
       ┌────────────────────────────────────────────────┐
       │           check_move_destroyer                 │
       │           (Publisher-Subscriber)               │
       │                                                │
       └──────────┬─────────────────────┬───────────────┘
                  │                     │
                  │ /power_destroyer    │ /move_type
                  │ [Twist]             │ [std_msgs/String]
                               ▼                                   ▼
       ┌────────────────────────────────────────────────┐
       │              move_destroyer                    │
       │              (Subscriber)                      │
       └────────────────────────────────────────────────┘
```

### Ringkasan Koneksi

| Publisher Node | Topic | Tipe Data | Subscriber Node |
|---|---|---|---|
| auto_mode_destroyer | /autonomous_destroyer | geometry_msgs/Twist | check_move_destroyer |
| drive_mode_destroyer | /drive_destroyer | geometry_msgs/Twist | check_move_destroyer |
| check_move_destroyer | /power_destroyer | geometry_msgs/Twist | move_destroyer |
| check_move_destroyer | /move_type | std_msgs/String | move_destroyer |

---

## Detail Setiap Node

### 1. `auto_mode_destroyer`
Publisher node yang mensimulasikan mode autopilot. Setiap 500ms (2Hz), node ini mempublish perintah Twist dengan arah gerak yang dipilih secara acak dari 6 kemungkinan: maju, mundur, geser kiri, geser kanan, rotasi kiri, dan rotasi kanan.

### 2. `drive_mode_destroyer`
Publisher node untuk kendali manual. Membaca input keyboard secara real-time tanpa perlu menekan Enter (menggunakan raw terminal input). Mapping tombol:

| Tombol | Aksi | Nilai |
|---|---|---|
| ↑ | Maju | linear.x = 5.0 m/s |
| ↓ | Mundur | linear.x = -5.0 m/s |
| ← | Geser Kiri | linear.y = 5.0 m/s |
| → | Geser Kanan | linear.y = -5.0 m/s |
| R / r | Rotasi Kanan | angular.z = -1.0 rad/s |
| L / l | Rotasi Kiri | angular.z = 1.0 rad/s |
| B / b | Berhenti | semua = 0 |

### 3. `check_move_destroyer`
Node penghubung yang bertindak sebagai subscriber sekaligus publisher. Menerima data dari kedua sumber (/drive_destroyer dan /autonomous_destroyer), lalu meneruskan salah satunya ke /power_destroyer beserta label tipe kendali ke /move_type. Aturan prioritas: jika ada input keyboard dalam 1 detik terakhir, data autonomous akan diabaikan.

### 4. `move_destroyer`
Node akhir yang hanya bertugas menampilkan informasi. Menerima data Twist dari /power_destroyer dan mengkalkulasi arah gerak robot, serta menerima string tipe kendali dari /move_type.

---

## Prasyarat Sistem

- Ubuntu 24.04 LTS
- ROS 2 Jazzy Jalisco
- Package: `rclcpp`, `geometry_msgs`, `std_msgs`
- Build system: `ament_cmake`, `colcon`

Instalasi dependency:
```bash
sudo apt install ros-jazzy-desktop python3-colcon-common-extensions -y
```

---

## Cara Build & Menjalankan

```bash
# Setup workspace
mkdir -p ~/destroyer_ws/src
cp -r src/destroyer ~/destroyer_ws/src/

# Build
cd ~/destroyer_ws
source /opt/ros/jazzy/setup.bash
colcon build --packages-select destroyer
source install/setup.bash
```

Jalankan setiap node di terminal terpisah (jangan lupa source setup.bash di tiap terminal):

```bash
# Terminal 1
ros2 run destroyer move_destroyer

# Terminal 2
ros2 run destroyer check_move_destroyer

# Terminal 3
ros2 run destroyer auto_mode_destroyer

# Terminal 4
ros2 run destroyer drive_mode_destroyer
```

Atau gunakan launch file untuk menjalankan auto + check sekaligus:

```bash
ros2 launch destroyer destroyer_launch.py
```

---

## Fitur Bonus

**Omni Directional** — Node move_destroyer menghitung dan menampilkan arah putaran 4 roda omni (Front Left, Front Right, Back Left, Back Right) berdasarkan inverse kinematics dari data Twist yang diterima.

**Switch ON** — File `launch/destroyer_launch.py` memungkinkan node auto_mode_destroyer dan check_move_destroyer dijalankan dalam satu perintah.

---
