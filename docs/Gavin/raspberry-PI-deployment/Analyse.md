# Raspberry PI deployment - Analyse

- **Written by:** Gavin Tjin, software engineer
- **Date:** 16-04-2026
- **Classifications:** Public
- **Version:** 1.0 
- **Target audience:** Backend developers
- **Keywords:** Raspberry Pi, Docker, NestJS


## The problem:

In our Smart City project "Smart Heaven", there are multiple
hardware components such as traffic lights, parking sensors, and railway barriers that
continuously send data that needs to be processed and stored.

As a backend developer, I am responsible for designing and managing the system that
receives this data. Most systems are normally deployed in the cloud, but for a smart city environment,
this can introduce challenges such as latency, network dependency, and reduced
reliability if the internet connection fails.

To make our system more robust and independent, there is a need to explore running the
API locally on edge hardware, such as a raspberry pi. With edge hardware the system can
continue functioning even without a constant internet connection. This is very important where
local processing is often required.

At this moment, I have limited experience with deploying API's on embedded or edge devices like a Raspbery Pi, which
makes this an important learning opportunity within this sprint

## Research question: How can a NestJS application be deployed on a Raspberry Pi?

### Subquestions:

- What are the requirements and limitations of running Docker on a Raspberry Pi?
    - Why: With answering this question, I know if it is compatible and what limitations there are
- What is needed to run a NestJS application on a Raspberry Pi?
    - Why: because then I know which software, dependencies, and system setup are required before deployment is possible
- How can Docker be used to deploy a NestJs application on a Raspberry Pi?
    - Why: Because then I know which containers are compatible and how to set it up

## Subquestion 1: What are the requirements and limitations of running docker on a Raspberry Pi

### What is docker?

Docker is a platform where you can package and run applications in isolated environments called containers. These
containers include everything the application needs to run code, libraries, and dependencies, with ensuring consistency
across different environments.
(Sun & Sun, 2024)

### Requirements

To run Docker Engine on a Raspberry Pi, there are a few things that are necessary.
If you have a 32-bit Pi OS, you need a 32-bit Raspberry Pi OS Bookworm 12 (stable) or Bullseye 11 (oldstable).
Do you have a 64-bit (ARM64)? Then you need Debian Trixie (stable), Debian Bookworm (oldstable) or
Debian Bullseye 11 (oldoldstable). One of the very important things to do before installation is to make sure you have
deleted old packages
(related to docker) to avoid package conflicts.
(Inc, 2025)

It is also recommended to have at least 2 GB of RAM (4 of 8 GB RAM is the sweetspot).
And to use a microSD card (of quality) or a USB-SSD. SSD is recommended for Docker workloads because they are faster.
(Dhandala, 2026)

### Installation

Docker Engine has multiple ways to be installed. The easiest and quickest way to install it is
with the Docker Desktop for Linux. But this method is not recommended for Raspberry Pi because
one of the requirements is, for example, 4 GB of RAM

The second method is to install it using the apt repository; this is the standard method. For this method you need
to set up the Docker apt repository before you can install and update the Docker Engine.

If you can't install it with the apt repository, you can do it manually (from the package).
You have to download the **deb** file for your release and install it manually. You have to download a new file each
time you want to upgrade the Docker Engine

The last method is to install it using the convenience script. Docker provides this convenience script
to install docker into development environments non-interactively. This script is not recommended for production
environments but mostly for testing and development

(Inc, 2025)

### Limitations

There are some limitations to keep in mind when using the Docker Engine on a Raspberry Pi.
Not every Docker image supports ARM64. When pulling an image, check if the image supports
multi-architecture. Most official images (nginx, postgres, node, etc.) support
**linux/arm64** natively. So if you are using an image that only supports **linux/arm64**,
it will not work with your Pi.

Another thing is to keep in mind that a Pi has limited RAM and CPU usage. But fortunately, you can configure
Docker to be conservative with your memory usage. Just know that running multiple or
resource-intensive containers can overwhelm the limited CPU and memory of the Pi.

Also, be aware that microSD cards are slow and wear out with heavy writing.
Docker image layers and container writes can quickly wear a SD card out.

(Dhandala, 2026)

### Conclusion

Now that we know the requirements and limitations, here are the things to keep in mind
when using docker on a raspberry Pi

- To install a stable version of Docker Engine, make sure you have a compatible Raspberry
  Pi OS (32/64 bit) to install a stable version of Docker Engine
- Have at least 2 GB of RAM (4 or 8 highly recommended) so that you can run lightweight images
  without having too much memory trouble
- Manage your memory and CPU usage well because they run out fast and will overload your
  Pi. Also consider using a lightweight image and/or limit container resources.
- Check if your docker image is compatible before building something only to find out
  the image you are using is not compatible.
- Keep your application small. The raspberry Pi is not a superpowerful computer where
  you can run every app on.

In conclusion, running Docker on a Raspberry Pi is feasible, but only suitable for
lightweight applications due to hardware limitations.

## Subquestion 2: What is needed to run a NestJS application on a Raspberry Pi?

### What is NestJs

NestJS is a framework based on Node.js to build web-application. It uses TypeScript
as the standard language. It supports structure, clean code, modularity, and the
MVC pattern.
(NestJS: The Perfect JavaScript Backend Framework For Structure, Clean Code, And Modularity, z.d.)

### Requirements

NestJS requires Node.js (version ⇒ 20).
(Documentation | NestJS – a Progressive Node.js Framework, n.d.) And for running
node on a Pi, you need at least 2–4 GB of RAM and a microSD card with 16GB+.

For installing packages and running scripts, you need a package manager like:
npm, pnpm, and yarn. This research is not focused on package managers, but if you
have to choose, choose npm because that is the standard package manager for Node.js.
(An Introduction to the Npm Package Manager | Node.js Learn, n.d.)

NestJs is also written in TypeScript, so it needs a TypeScript compiler (tsc) to
turn the code into JavaScript. But most of the time you won't be using this directly
if you work with a framework like NestJS, because you can just run the command: npm run
build or npm run start (for dev) and it will compile it for you (using tsc).
(Understanding The TypeScript Compiler And Its Options, z.d.)

### Possible limitations

Because Node.js runs fine on a Raspberry Pi, the main limitations are
hardware-related. If you have, for example, many
requests to process, it will cost you CPU performance. The same for RAM usage when
your application is getting bigger.

### Conclusion

Node.js can run fine on a Pi as long as you have the right hardware requirements and
keep your application and usage small. If your app requires too much hardware, it
will overload the Pi

## Subquestion 3: How can Docker be used to deploy a NestJs application on a Raspberry Pi?

Now that we know what we need and what the limitations are of running docker and Node.js
on a Pi. We have to find out how Docker can be used to deploy a NestJS application.

### Common Node.js Docker images

With Docker, we containerise our application, and to containerise it, you need an image.
NestJS runs on Node.js, so we need a Node image that is compatible with ARM 64 or 32.

**Node:latest:**
This is the default Node official image. It is Debian and includes everything;
the full operating system, package managers, build tools, and many more things that
you probably won't be using in production.

Pros:

- Complete environment with all the tools
- Big community support and documentation
- Debian-based, Debian supports ARM 64/32

Cons:

- It is a massive image size
- Slow to pull and deploy

**Node:slim**
This is a small version of the official image (node:latest). It removes all the
unnecessary packages while keeping the debian base.

Pros:

- About 50% size compared to the full image
- It is still Debian-based
- Debian-based, Debian supports ARM 64/32

Cons:

- Still has a lot of packages you won't be needing
- Manual patching required
- Has a lot of vulnerabilities

**Node:alpine**
This one is based on Alpine Linux. It is smaller because it used the "musl libc"
library instead of the "glibc".

Pros:

- Image size is very small (often < 100MB)
- Fewer packages
- Fast to pull and deploy
- Alpine Linux supports ARM 64/32

Cons:

- Compatibility issues with modules expecting glibc
- Requires manual security updates

(Choosing the Best Node.js Docker Image, 2025)

### How to deploy

Now that we know which Docker images can be used on our Pi, we need to know how to
deploy it. And for that we need a Dockerfile.

A Dockerfile is a simple text file that contains a script of instructions for building
a Docker Image. You can see it as a blueprint for the image. The Docker engine
reads the file, executes the commands, and assembles a runnable image. This
automated process is the foundation of containerisation, ensuring that your
application runs the same way on other devices.

When you create your Dockerfile, you need to build. Here is how a Docker container is built
using a (basic) Dockerfile.

1. **FROM:** This is the base image that the container will be based on. For this case,
   we are using a Node image.
2. **WORKDIR:** This instruction specifies the "directory" or path in the image where files will be copied and commands
   will be executed
3. **COPY:** This command copies the contents of the local directory to the container.
4. **RUN:** This instruction tells the builder to run the specified command (e.g. install packages)
5. **CMD:** This command sets the default command a container will be using when running the image.

Now that we know how to create an image (Dockerfile), we need to build.
The most basic **docker build** command looks like this:``docker build -t <image-name> .``

When you run a build, the builder pulls the base image (FROM) and then runs the rest of the instructions in the
Dockerfile. Once the image is built, you can push it to a registry with the **docker push** command:
``docker push <image-name>``

After the image is pushed and available in a registry. You can run the image with the **docker run** command:
``docker run -p HOST_PORT:CONTAINER_PORT <image-name>``

- HOST_PORT: This is the port number on your host machine that the container will be listening to.
- CONTAINER_PORT: This is the port number that the container will be listening to

If you want to run the container on port 3000, for example:
``docker run -p 3000:3000 <image-name>``

Now the container (instance of the image) is running, and you can access it on port <raspberry-pi-ip>:3000.

(GeeksforGeeks, 2026)(Inc, 2024)

### Conclusion

To answer this question: How can Docker be used to deploy a NestJs application on a Raspberry Pi?
We need to create a Dockerfile that contains the right instructions to build the
image. We need to specify the base image that is compatible with the Pi (ARM 64 or 32). Make sure hardware limitations
are taken care of. Then we need to build the image,
and then finally, we can run the image.

# Conclusion

**Main question:** How can a NestJS application be deployed on a Raspberry Pi?

A NestJS application can be deployed on a Raspberry Pi with Docker. Docker is recommended
for consistency; to make sure the application is running on different devices.

To deploy it with Docker, we need to create a Dockerfile that contains the right instructions to build the
image (e.g. compatible base image). After creating the Dockerfile, we can build the image, and then we can run the
image.

Besides the ARM compatibility, what is crucial, there aren't many software limitations to keep in mind. But there are
some hardware
limitations. We have to keep in mind that the Pi has limited RAM and CPU usage. It is not recommended to run
multiple containers at the same time or to run heavy containers. But if you decide to do so, make sure you have
configured
Docker to be conservative with your memory usage.

So in the end, it is possible to run a NestJS application on a Raspberry Pi with Docker.
But it is not recommended for heavy applications. As long as you keep your application small and your app is not
dependent on hardware resources, it is suitable for small-scale applications and edge use cases

References:

- GeeksforGeeks. (2026, April 9). Dockerfile.
  GeeksforGeeks. https://www.geeksforgeeks.org/cloud-computing/what-is-dockerfile/
- Inc, D. (2024, October 22). Publishing and exposing ports. Docker
  Documentation. https://docs.docker.com/get-started/docker-concepts/running-containers/publishing-ports/
- Choosing the best Node.js Docker image. (2025, November
  14). https://www.chainguard.dev/supply-chain-security-101/choosing-the-best-node-js-docker-image
- NestJS: The Perfect JavaScript Backend Framework for Structure, Clean Code, and Modularity. (z.d.).
  Medium. https://medium.com/@ajonesb/nestjs-the-perfect-javascript-backend-framework-for-structure-clean-code-and-modularity-ae1b3a6e1418
- Understanding the TypeScript Compiler and Its Options. (z.d.).
  Medium. https://medium.com/@leroyleowdev/understanding-the-typescript-compiler-and-its-options-63bbc3c494ab
- Documentation | NestJS - A progressive Node.js framework. (n.d.). Documentation | NestJS - a Progressive Node.js
  Framework. https://docs.nestjs.com/first-steps
- An introduction to the npm package manager | Node.js Learn. (
  n.d.). https://nodejs.org/learn/getting-started/an-introduction-to-the-npm-package-manager
- Dhandala, N. (2026, February 8). How to install Docker on Raspberry Pi OS (64-bit). OneUptime | One Complete
  Observability
  Platform. https://oneuptime.com/blog/post/2026-02-08-how-to-install-docker-on-raspberry-pi-os-64-bit/view
- Inc, D. (2025, October 7). Raspberry Pi OS (32-bit / armhf). Docker
  Documentation. https://docs.docker.com/engine/install/raspberry-pi-os/
- Sun, F., & Sun, F. (2024, September 29). Raspberry Pi Docker: From installation to advanced usage and troubleshooting.
  SunFounder. https://www.sunfounder.com/blogs/news/raspberry-pi-docker-from-installation-to-advanced-usage-and-troubleshooting?srsltid=AfmBOorW-9klXZAPYio47FJS4Vc_K6MozirF-qonCspz_Mm1KI9b3UVZ


