# Analysing a PCB Design for Reliable Smart Systems


## Table of Contents

- [Introduction](#introduction)
- [Problem Analysis](#problem-analysis)
- [Research](#research)
  - [Breadboards](#breadboards)
  - [Perfboards](#perfboards)
  - [Printed Circuit Boards (PCBs)](#printed-circuit-boards-pcbs)
- [Results](#results)
- [Advise](#advise)
- [Sources](#sources)


---


## Introduction

In modern smart systems, such as smart traffic lights, reliability is very important. A system that fails can cause unsafe situations and disrupt traffic flow. During this project, I worked with a breadboard to build my circuit. However, I noticed that this method caused several problems, such as loose wires and unstable connections.

Because of these issues, I wanted to understand how to create a more reliable system. This led to the following learning question:

**Why is it important to analyse a PCB design before implementing it in a city-based smart system?**

In this report, I want to analyse circuit designs and understand how to improve reliability before creating a final system.

---

## Problem Analysis

When using a breadboard, the circuit is not fixed in place. Wires can easily come loose, and connections are not always clear. It is difficult to see where connections go due to the large number of wires. This can cause the system to stop working unexpectedly and make it hard to identify problems.

In a real-world situation, such as a smart traffic light system, it is a major issue if the system fails, as it can cause a variety of problems. A system needs to be stable, safe, and reliable at all times.

---

## Research 

### Breadboards

Breadboards are commonly used for testing and prototyping purposes. They are easy to use and make it simple to build small projects and test designs. This is because they allow components to be connected without soldering, making it easy to modify and experiment with circuits.

However, breadboards have several disadvantages. The connections are not permanent, wires can easily come loose, and the large number of wires can make the circuit difficult to read and understand. This can lead to unwanted errors and makes it harder to identify problems. Breadboards are also hard to transport.

#### Advantages
- Easy to use for beginners  
- Good for prototyping  
- No soldering required  
- Quick to modify and test designs  
- Suitable for small prototypes  

#### Disadvantages
- Connections are not permanent  
- Wires can easily come loose  
- Circuits can become messy and hard to read  
- Less reliable for long-term use  
- Hard to transport  

### Perfboards

Perfboards (prototype boards) are a step up from breadboards. Components are soldered onto the board, creating more permanent and stable connections. This makes the circuit more stable compared to a breadboard. Because they are soldered, they are also better for transport, but they still need to be handled with care.

However, perfboards can still become messy if not designed properly, and the layout is not always as clear or structured as a PCB. It can also be difficult to maintain a clean and readable design. This also requires a certain level of soldering.

#### Advantages
- More stable and reliable connections than a breadboard  
- Permanent soldered connections  
- Better suited for long-term use  
- More flexible layout than a fixed PCB  
- Easier to transport than a breadboard  

#### Disadvantages
- Can become messy if not designed carefully  
- Less clear and structured than a PCB  
- Requires soldering skills  
- Harder to modify compared to a breadboard  

### Printed Circuit Boards (PCBs)

PCBs are used for final and professional designs. Components are placed and connected through a structured layout, which makes the circuit more reliable, organized, and easier to read. Because the connections are fixed, there is no risk of loose wires. PCBs also allow for a more technical and clean design, which improves both reliability and readability. PCBs are easy to transport without the worry of wires coming loose.

However, a PCB requires careful planning before making one. It is always recommended to first create and test a design on a breadboard or, if needed, a perfboard. The design must be completed in advance, because once the PCB is made, it is difficult to make changes. Therefore, it is important to ensure that the design is fully working and tested before creating the PCB.

#### Advantages
- Very reliable and stable connections  
- No risk of loose wires  
- Clean, structured, and professional design  
- Easy to read and understand  
- Suitable for final and long-term use  
- Easy to transport  

#### Disadvantages
- Requires careful planning before designing  
- Difficult to modify after production  
- Higher cost compared to breadboards and perfboards  
- Requires design software and knowledge  
- Mistakes are harder to fix once produced  

---

## Results 

Now I have a clear understanding of the differences between breadboards, perfboards, and printed circuit boards (PCBs). Each method has its own strengths and weaknesses, so the choice depends on the intended use.

Breadboards are useful for testing and experimenting because they are easy to use and modify. They are also a good way to start prototyping. However, they are not reliable for long-term use due to loose wires and unclear connections. Over time, wires can loosen, which can cause the circuit to fail. Perfboards provide more stable and permanent connections, but they can still become messy and harder to read if they are not designed carefully.

PCBs offer the most reliable and professional solution. They provide a clean, structured, and readable design with fixed connections, which eliminates the risk of loose wires. However, they require careful planning and cannot easily be modified after production.

Overall, the results show that while breadboards and perfboards are suitable for prototyping, a PCB is the best choice for creating a stable, readable, and reliable final system.

---

## Advise 

Start your design by making a prototype on a breadboard. On this, you can test, build, and change your circuit without worrying about not being able to make changes. It can also help with identifying basic errors in the design.

After finishing your prototype, a perfboard can be used to create a more stable design of the circuit. By doing this, it helps improve reliability and provides a better overview of the design.

Now we are ready to make a PCB design to create the final version of the system. By having done the previous steps, we can be certain that everything is fully tested and working. A PCB provides the most reliable, clean, and professional result.

By following this order—breadboard, perfboard, and then PCB—this step-by-step approach reduces errors and improves both reliability and readability.

---

## Sources

Robocraze. (n.d.). *What is a breadboard*.  
https://robocraze.com/blogs/post/what-is-bread-board (accessed 2026-05-05)

SparkFun Electronics. (n.d.). *How to use a breadboard*.  
https://learn.sparkfun.com/tutorials/how-to-use-a-breadboard (accessed 2026-05-05)

Wikipedia. (n.d.). *Breadboard*.  
https://en.wikipedia.org/wiki/Breadboard (accessed 2026-05-05)

Wikipedia. (n.d.). *Perfboard*.  
https://en.wikipedia.org/wiki/Perfboard (accessed 2026-05-05)

Altimex. (n.d.). *Breadboard vs PCB: Which is best?*  
https://altimex.co.uk/blog/breadboard-vs-pcb-which-is-best/ (accessed 2026-05-05)