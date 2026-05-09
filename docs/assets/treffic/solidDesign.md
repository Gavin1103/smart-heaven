# Analysing a PCB Design for Reliable Smart Systems
Made by: Hugo Janse  
Date: 07-05-2026  
Version: 1.1  
Classification: Student HBO-ICT  
Client: Mayor of the city  
Company: Smart Haven  

## Table of Contents

- [1. Introduction](#1-introduction)
- [2. Problem Analysis](#2-problem-analysis)
- [Different Ways to Design](#3-different-ways-to-design)
  - [3.1 Breadboards](#31-breadboards)
    - [3.1.1 Advantage](#311-advantage)
    - [3.1.2 Disadvantages](#312-disadvantages)
  - [3.2 Perfboards](#32-perfboards)
    - [3.2.1 Advantage](#321-advantage)
    - [3.2.2 Disadvantages](#322-disadvantages)
  - [3.3 Printed Circuit Boards (PCBs)]
      (#33-printed-circuit-boards-pcbs)
    - [3.3.1 Advantage](#331-advantage)
    - [3.3.2 Disadvantages](#332-disadvantages)
- [4. Conclusion](#4-results)
- [5. Advise](#5-advise)
- [6. Sources](#6-sources)


---


## 1. Introduction

In modern smart systems, such as smart traffic lights, reliability is critical. System failures can lead to unsafe situations and disrupt traffic flow. During the development process, a breadboard was used to construct the circuit. However, this approach resulted in several issues, including loose wires and unstable connections.

Because of these issues, we wanted to understand how to create a more reliable system. This led to the following learning question:
he main question of this report is:

**How can we design a reliable and readable circuit system for use in a smart city environment?**

To answer this question, the following sub-questions are used:

- what different was are ther to make a sercet?  
- What are the characteristics of a breadboard, and what are its advantages and disadvantages?  
- What are the characteristics of a Perfboards, and what are its advantages and disadvantages?  
- What are the characteristics of a pcb, and what are its advantages and disadvantages?  
- What is the best approach for moving from a prototype to a final system?



---

## 2. Problem Analysis

When using a breadboard, the circuit is not fixed in place. Wires can easily come loose, and connections are not always clear. It is difficult to see where connections go due to the large number of wires. This can cause the system to stop working unexpectedly and make it hard to identify problems.

In a real-world situation, such as a smart traffic light system, it is a major issue if the system fails, as it can cause a variety of problems. A system needs to be stable, safe, and reliable at all times.

---

## 3. Different Ways to Design

### 3.1 Breadboards
Designing your circuit on a breadboard is a good way to start developing and testing system designs, because it allows you to quickly build, modify, and experiment with circuits without permanent connections, making it easier to identify and fix errors .(SparkFun Electronics, n.d.)

Breadboards are commonly used for testing and prototyping purposes. They are easy to use and make it simple to build small projects and test designs. This is because they allow components to be connected without soldering, making it easy to modify and experiment with circuits.(Robocraze, 2022)

However, breadboards have several disadvantages. The connections are not permanent, wires can easily come loose, and the large number of wires can make the circuit difficult to read and understand. This can lead to unwanted errors and makes it harder to identify problems. Breadboards are also hard to transport.

#### 3.1.1 Advantages
- Easy to use for beginners  
- Good for prototyping  
- No soldering required  
- Quick to modify and test designs  
- Suitable for small prototypes  

#### 3.1.2 Disadvantages
- Connections are not permanent  
- Wires can easily come loose  
- Circuits can become messy and hard to read  
- Less reliable for long-term use  
- Hard to transport  

### 3.2 Perfboards

Perfboards (prototype boards) are a step up from breadboards. Components are soldered onto the board, creating more permanent and stable connections. This makes the circuit more stable compared to a breadboard. Because they are soldered, they are also better for transport, but they still need to be handled with care.

However, perfboards can still become messy if not designed properly, and the layout is not always as clear or structured as a PCB. It can also be difficult to maintain a clean and readable design. This also requires a certain level of soldering.(Instructables, 2024)

#### 3.2.1 Advantages
- More stable and reliable connections than a breadboard  
- Permanent soldered connections  
- Better suited for long-term use  
- More flexible layout than a fixed PCB  
- Easier to transport than a breadboard  

#### 3.2.2 Disadvantages
- Can become messy if not designed carefully  
- Less clear and structured than a PCB  
- Requires soldering skills  
- Harder to modify compared to a breadboard  

### 3.3 Printed Circuit Boards (PCBs)

PCBs are used for final and professional designs. Components are placed and connected through a structured layout, which makes the circuit more reliable, organized, and easier to read. Because the connections are fixed, there is no risk of loose wires. PCBs also allow for a more technical and clean design, which improves both reliability and readability. PCBs are easy to transport without the worry of wires coming loose.

However, a PCB requires careful planning before making one. It is always recommended to first create and test a design on a breadboard or, if needed, a perfboard. The design must be completed in advance, because once the PCB is made, it is difficult to make changes. Therefore, it is important to ensure that the design is fully working and tested before creating the PCB.(Lotay, 2026)

#### 3.3.1 Advantages
- Very reliable and stable connections  
- No risk of loose wires  
- Clean, structured, and professional design  
- Easy to read and understand  
- Suitable for final and long-term use  
- Easy to transport  

#### 3.3.2 Disadvantages
- Requires careful planning before designing  
- Difficult to modify after production  
- Higher cost compared to breadboards and perfboards  
- Requires design software and knowledge  
- Mistakes are harder to fix once produced  

---

## 5. Conclusion

Now we have a clear understanding of the differences between breadboards, perfboards, and printed circuit boards (PCBs). Each method has its own strengths and weaknesses, so the choice depends on the intended use.

Breadboards are useful for testing and experimenting because they are easy to use and modify. They are also a good way to start prototyping. However, they are not reliable for long-term use due to loose wires and unclear connections. Over time, wires can loosen, which can cause the circuit to fail. Perfboards provide more stable and permanent connections, but they can still become messy and harder to read if they are not designed carefully.

PCBs offer the most reliable and professional solution. They provide a clean, structured, and readable design with fixed connections, which eliminates the risk of loose wires. However, they require careful planning and cannot easily be modified after production.

Overall, the results show that while breadboards and perfboards are suitable for prototyping, a PCB is the best choice for creating a stable, readable, and reliable final system.

---

## 6. Advise 

ntroduction

Based on the findings, the following approach is recommended for designing and realising an electronic circuit.

The first step is to create a prototype on a breadboard. A breadboard makes it possible to quickly test, build, and modify a circuit without making permanent changes. This stage is useful for experimenting with the design and identifying basic issues or mistakes early in the development process.

After the prototype has been tested and works correctly, a perfboard can be used to create a more stable and organised version of the circuit. Compared to a breadboard, a perfboard improves reliability, reduces the chance of loose connections, and provides a clearer overview of the system design.

Once the circuit has been fully tested and verified, the final step is to design and realise a PCB. A PCB provides the most reliable, compact, and professional solution for the system. Because the earlier stages were used to test and improve the design, the risk of errors in the final PCB is significantly reduced.

By following this step-by-step process — breadboard, perfboard, and finally PCB — the development process becomes more structured and reliable. This approach helps reduce errors while improving the readability, stability, and overall quality of the final system.

---

## 7. Sources


Robocraze. (2022, 17 november). What Is a Breadboard? Working, Uses, Types & Best Practices. Robocraze. https://robocraze.com/blogs/post/what-is-bread-board

How to Use a Breadboard - SparkFun Learn. (z.d.). https://learn.sparkfun.com/tutorials/how-to-use-a-breadboard

Instructables. (2024, 17 december). Using Perfboard | Soldering Basics. Instructables. https://www.instructables.com/Using-Perfboard/

Wikipedia contributors. (2026, 1 maart). Perfboard. Wikipedia. https://en.wikipedia.org/wiki/Perfboard

Lotay, D. (2026, 15 april). Breadboard vs PCB: Which is Best? - Altimex. Altimex Ltd. https://altimex.co.uk/blog/breadboard-vs-pcb-which-is-best/