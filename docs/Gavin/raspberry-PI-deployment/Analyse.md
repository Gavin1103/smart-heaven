# Raspberry PI deployment - Analyse

## What is a raspberry Pi

A Raspberry Pi is a small and affordable computer that contains all the essential components of a traditional PC,
including a processor, memory (RAM), and a GPU.

It runs its own operating system, most commonly Raspberry Pi OS, which is based on Linux.

With a Raspberry Pi, you can perform many of the same tasks as on a regular computer, such as browsing the internet,
watching videos, and writing documentation. In addition, it can interact with hardware components and the physical
environment, making it suitable for projects like weather stations, smart home systems, and motion detection.

The Raspberry Pi is widely used for educational purposes, especially by people who want to learn programming,
electronics, and how computer systems work in real-world applications.
(S, 2026)

## How to install a Raspberry Pi

Setting up a Raspberry Pi is a straightforward process that involves preparing hardware and installing an operating
system.

### 1. Required components

Before you can start, there are a few things you need:

- A Raspberry Pi board
- A microSD card
- A power supply
- A keyboard, mouse, and monitor
- An SD card reader for your computer

### 2. Install the operating system

For the installation of the operating system, the official tool **Raspberry Pi Imager** can be used.

1. Download and install Raspberry Pi Imager on your computer
2. Insert the microSD card into your computer
3. Open the Imager and choose an operating system
4. Select the correct storage
5. Click "write" to install the OS on the SD card.

### 3. Insert SD card and connect hardware

- Place the microSD card into the Raspberry Pi
- Connect the monitor via HDMI
- Plug in keyboard and mouse
- Connect the power supply

Once powered, the Raspberry Pi will automatically boot.

### 4. Initial configuration

On first startup, you will be guided through basic setup:

- Set your country, language, and timezone
- Connect to Wi-Fi or Ethernet
- Update the system software
- Create a username and password

### 5. Remote access (optional but recommended)

For development purposes (like our Smart City project), remote access is useful:

- Enable SSH in the settings
- Connect via terminal using:

```ssh pi@<ip-address>```

This allows you to control the Raspberry Pi without needing a monitor.

(Getting Started - Raspberry Pi Documentation, n.d.)

## Running an API on a Raspberry Pi

A Raspberry Pi can be used to run a backend API, similar to a traditional server.

For example:

- A Node.js (NestJS) API can run using npm run start
- A Java (Spring Boot) API can run using java -jar

The API listens on a specific port (for example 3000) and can be accessed through the IP address of the Raspberry Pi.
This allows the Raspberry Pi to function as a local server within a network, which is useful for Smart City systems.

(Jaime, 2025)

## Using Docker for API deployment

Docker can be used to run the API in a container on the Raspberry Pi.

Advantages:

- Easy and consistent deployment
- Same environment as development
- Isolation of dependencies

However, the Raspberry Pi uses an ARM-based processor. This means that Docker images must support ARM architecture,
otherwise they will not run.

(Dhandala, 2026)

## Network accessibility

The API running on the Raspberry Pi can be accessed via:

- Local IP address (for example: http://192.168.x.x:3000)
- Devices within the same network

This makes it possible for other systems or users to interact with the API.

(Remote Access - Raspberry Pi Documentation, n.d.)

## Edge computing in Smart City systems

Running an API on a Raspberry Pi allows the system to operate locally, which is known as edge computing.

This has several advantages:

- No dependency on cloud infrastructure
- Lower latency (faster response times)
- The system continues working without internet connection

This is important for Smart City applications such as:

- Railway barriers
- Traffic lights
- Sensor-based systems

Where real-time responses are required.

(KIO Networks, 2025)

## Performance considerations

Although a Raspberry Pi can run an API, it has limited processing power compared to traditional servers.

This means:

- It is suitable for small-scale or prototype systems
- It may struggle with high traffic or many concurrent users
- Response times can increase under heavy load

Because of this, the Raspberry Pi is best used for local or edge-based systems rather than large-scale cloud systems.

## Advantages and disadvantages

The Raspberry Pi is one of the most popular single-board computer available today. Knowing the pros and cons of the
raspberry Pi can help make an informed decision on if it is suitable in our smart city.

### Advantages

**1. GPIO and hardware integration:**
The Raspberry Pi has 26 General Purpose Input/Output pins, which allows users to
connect it to hardware components such
as sensors, modules and displays. This makes it a very good choice for embedded projects and learning about hardware
interfacing.

**2. Support all types of codes:**
One of the best things of a raspberry Pi is that you can code in almost any programming language, it can be C, C++,
Ruby,
Python, etc...

This support for all types of codes makes this board so popular, one of the main reasons of the raspberry
Pi foundation
was to provide cheap computing to people, so that they can learn programming.

**3. It has a faster processor:**
Compared to microcontroller boards such as Arduino, the Raspberry Pi is equipped with a significantly more powerful
processor. This results in higher overall performance, especially considering its low cost.

Unlike traditional microcontrollers, the Raspberry Pi functions as a full single-board computer. For example, the
Raspberry Pi 4 Model B features a quad-core processor running at approximately 1.5–1.8 GHz, which enables it to handle
more complex tasks.

This increased processing power makes the Raspberry Pi suitable for applications such as: Running web servers, Media
streaming
and Multitasking with a full operating system

**4. A portable Computer:**
One of the greatest advantage of the Raspberry Pi is that is can be used as a mini-computer.
When you connect it to a monitor, keyboard and mouse, it can perform tasks similar to a normal PC, like web browsing and
programming.

## Disadvantages

**1. Lack of built-in storage:**
The raspberry Pi does not come with any internal storage, it requires a micro SD card to work as an internal storage.
SD card generally have slower read/write speeds compared to internal storages, which can lead to slower boot times and
system lag

**2. Absent dedicated Graphics Processor(GPU):**
A raspberry Pi does also not come with a dedicated GPU. This makes it less viable for users who are interested in
graphics-intensive tasks such as gaming, 3D modeling or video editing. While it can handle playing simple video's, it is
not meant for high-end graphics processing

**3. Limited performance as a desktop computer:**
Although the Raspberry Pi can be used as a normal PC, its performance is nothing compared to a traditional PC or laptop.
Running multiple browser tabs or applications can slow down the system heavily. And it also struggles with streaming
high-resolution videos, which may result in lag, making it less ideal for media consumption.

**4. Overheating problems:**
The Raspberry Pi's comes with powerful processors, but because of its compact design, it lacks efficient cooling.
Without external cooling solutions such as a fan, the device can heat up very fast, especially when performing demanding
tasks

**5. No Windows OS support:**
There have been unofficial attempts to run Windows on a Raspberry Pi, there is no stable, fully supported Windows
version available. Most users rely on Linux-based operating systems like Raspberry Pi OS. This limitation may be a
drawback for users who prefer Windows or require Windows-exclusive apps.

(Abusuwaleh, 2025) (Macfos, n.d.)

## Conclusion

The Raspberry Pi is a powerful and affordable single-board computer that is well suited for learning, prototyping, and
embedded applications.

In the context of this project, it can effectively be used to run a backend API locally as part of a Smart City system.
This enables edge computing, where the system operates independently from the cloud and can respond in real-time.

However, due to its limited performance, it is mainly suitable for small-scale or local deployments rather than
large-scale production systems.

This makes the Raspberry Pi a suitable solution for small-scale Smart City prototypes where reliability and local
processing are important.

## References

[//]: # (what is raspberry pi?)

- https://opensource.com/resources/raspberry-pi
- https://www.raspberrypi.com/for-home/
- S, R. A. (2026, February 15). What is Raspberry Pi? Here’s the best guide to get started.
  Simplilearn.com. https://www.simplilearn.com/tutorials/programming-tutorial/what-is-raspberry-pi#what_is_raspberry_pi
- Macfos. (n.d.). Pros and Cons of Raspberry Pi: Detailed guide in 2020. Robu.in | Indian Online Store | RC Hobby |
  Robotics. https://robu.in/5-pros-and-5-cons-of-raspberry-pi/
- Abusuwaleh, S. (2025, March 27). 5 Pros and 5 Cons of Raspberry Pi. Regent
  Electronics. https://regentelectronics.com/raspberry-pi/5-pros-and-5-cons-of-raspberry-pi?utm_source=chatgpt.com
  [//]: #
- Getting started - Raspberry Pi Documentation. (
  n.d.). https://www.raspberrypi.com/documentation/computers/getting-started.html#setting-up-your-raspberry-pi
- Jaime. (2025, January 20). How to set up a Node.js web server on Raspberry Pi. DEV
  Community. https://dev.to/garciadiazjaime/how-to-set-up-a-nodejs-web-server-on-raspberry-pi-3d46
- Dhandala, N. (2026, February 8). How to install Docker on Raspberry Pi OS (64-bit). OneUptime | One Complete
  Observability
  Platform. https://oneuptime.com/blog/post/2026-02-08-how-to-install-docker-on-raspberry-pi-os-64-bit/view
- Remote access - Raspberry Pi Documentation. (
  n.d.). https://www.raspberrypi.com/documentation/computers/remote-access.html
- KIO Networks. (2025, 29 augustus). Advantages and disadvantages of Edge Computing. Kio Data
  Center. https://kiodatacenters.com/en/blog-data-center/en-us/blog/data-center/advantages-and-disadvantages-of-edge-computing#:~:text=Speed,Reduce%20data%20storage%20requirements.