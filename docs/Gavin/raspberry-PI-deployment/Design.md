# Raspberry PI deployment - Design

## Introduction

Based on the analysis and advice, the chosen design is to deploy the API locally on a Raspberry Pi. In this design, the
Raspberry Pi acts as an edge device within the Smart City system.

The Raspberry Pi hosts the backend API and can communicate with other devices in the same network, such as sensors,
controllers, or user applications. This setup allows the system to operate locally without relying on cloud
infrastructure.

---

## Chosen architecture

The chosen architecture consists of the following components:

- A Raspberry Pi
- A backend API running on the Raspberry Pi
- Smart City devices or sensors
- A client application or dashboard
- A local network

In this setup, the API is deployed on the Raspberry Pi and listens on a specific port. Other devices within the same
network can send requests to the API by using the IP address of the Raspberry Pi.

This design supports local communication and fast responses, which are important in Smart City systems.

---

## Docker-based deployment design

To simplify deployment, the API will run inside a Docker container on the Raspberry Pi.

This means:

- The Raspberry Pi runs Raspberry Pi OS
- Docker is installed on the Raspberry Pi
- The API is packaged and started as a container
- The container exposes a port, for example port 3000

Using Docker improves consistency between development and deployment. It also makes it easier to restart or redeploy the
API when changes are made.

---

## Communication flow

The communication flow in the system works as follows:

1. A Smart City device, sensor, or client sends a request
2. The request goes through the local network
3. The Raspberry Pi receives the request
4. The API processes the request
5. The API sends back a response

Because the system runs locally, communication is faster and does not depend on internet access.

---

## Design considerations

The following design choices were made:

### 1. Local deployment

The API is deployed locally on the Raspberry Pi instead of in the cloud. This reduces dependency on external
infrastructure and supports edge computing.

### 2. Docker containerization

Docker is used to make deployment more reliable and consistent.

### 3. Network-based access

The API is accessible through the local IP address of the Raspberry Pi, allowing devices in the same network to interact
with it.

### 4. Small-scale focus

The design is intended for a prototype or small-scale Smart City system. It is not designed for large-scale production
use.

---

## Mermaid diagram

```mermaid
flowchart LR
    A[Smart City Device / Sensor] --> B[Local Network]
    C[Client App / Dashboard] --> B
    B --> D[Raspberry Pi]
    D --> E[Docker Container]
    E --> F[Backend API]
```

## Conclusion

The final design consists of a backend API running in Docker on a Raspberry Pi within a local network. This design
supports edge computing and is suitable for small-scale Smart City scenarios where low latency and local availability
are important.