# Raspberry PI deployment - Advise

## Introduction

Based on the analysis, multiple options exist for deploying a backend API for a Smart City system. The main decision is
whether to deploy the API on cloud infrastructure or on local edge hardware such as a Raspberry Pi.

This advice evaluates both approaches and determines which solution is most suitable for this project.

## Cloud vs Edge deployment

A cloud-based deployment offers high performance, scalability, and reliability. Cloud platforms are designed to handle
large amounts of traffic and provide built-in tools for monitoring, scaling, and security.

However, cloud systems depend on a stable internet connection. In Smart City applications where real-time responses are
required, this can introduce latency and potential downtime if the connection is lost.

In contrast, deploying the API on a Raspberry Pi enables edge computing. The system runs locally within the network,
which reduces latency and removes dependency on external infrastructure.

## Recommended solution

For this project, it is recommended to deploy the API on a Raspberry Pi.

The main reasons for this decision are:

- The system must operate locally and independently from the cloud
- Real-time response is important for Smart City use cases
- The scale of the system is relatively small
- The Raspberry Pi provides sufficient performance for a prototype

This makes the Raspberry Pi a suitable solution for running the API as an edge device.

## Use of Docker

It is recommended to use Docker for deploying the API on the Raspberry Pi.

Docker provides several benefits:

- Consistent environment between development and deployment
- Easy setup and reproducibility
- Isolation of dependencies

This ensures that the API can be deployed reliably and reduces configuration issues.

## Limitations and considerations

Although the Raspberry Pi is suitable for this project, there are some limitations:

- Limited processing power compared to cloud servers
- Not suitable for high traffic or large-scale systems
- Requires ARM-compatible software and Docker images

Because of these limitations, the Raspberry Pi should mainly be used for small-scale or prototype systems.

## Final advice

In conclusion, deploying the API on a Raspberry Pi is the most suitable approach for this project.

It supports edge computing, reduces latency, and allows the system to operate independently from cloud infrastructure.

Combined with Docker, this approach provides a practical and efficient solution for developing a Smart City system on a
small scale.