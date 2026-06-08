# Analysing a PCB Design for Reliable Smart Systems

| Information | Details |
|---|---|
| Made by | junior developer embedded and robotics engineer |
| Date | 07-05-2026 |
| Version | 1.1 |
| Classification | public |
| Client | Mayor of the city |
| Company | Smart Haven |
## Table of Contents

[1. Introduction](#1-introduction)

[2. Problem Analysis](#2-problem-analysis)

[3. Different Ways to Design](#3-different-ways-to-design)

  [3.1 Breadboards](#31-breadboards)
  
  [3.2 Perfboards](#32-perfboards)
  
  [3.3 Printed Circuit Boards (PCBs)](#33-printed-circuit-boards-pcbs)
    
[4. Conclusion](#4-conclusion)

[5. Recommendation](#5-recommendation)

[6. Sources](#6-sources)


---


## 1. Introduction

I am an juniar developer enbaded and robitcs engeneer at the company of Gerald, and I created this paper for people who are interested in designing reliable circuit systems and learning how to avoid common problems during the development process. The paper is also intended to convince the mayor that these are the right steps to take for developing a reliable smart city system.

In modern smart systems, such as smart traffic lights, reliability is critical. System failures can lead to unsafe situations, disrupt traffic flow, and create dangerous conditions for both drivers and pedestrians. During the development process of the smart traffic light system, a breadboard was used to construct and test the circuit. However, this approach caused several issues, including loose wires, unstable connections, and unclear circuit layouts.

Because of these problems, it became important to investigate how a more reliable and readable traffic light system could be developed. Understanding the differences between breadboards, perfboards, and printed circuit boards (PCBs) can help improve the stability, readability, and overall quality of the system.

The main question of this report is:
**How can a reliable and readable circuit system for a smart city environment be developed using breadboards, perfboards, and PCBs?**

To answer this question, the following sub-questions are used:

- How does a breadboard work, and what are its advantages and disadvantages?


- How does a perfboard work, and what are its advantages and disadvantages?


- How does a PCB work, and what are its advantages and disadvantages?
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

### Sub-conclusion

####  Advantages
- Easy to use for beginners  
- Good for prototyping  
- No soldering required  
- Quick to modify and test designs  
- Suitable for small prototypes  

####  Disadvantages
- Connections are not permanent  
- Wires can easily come loose  
- Circuits can become messy and hard to read  
- Less reliable for long-term use  
- Hard to transport  

### 3.2 Perfboards

Perfboards (prototype boards) are a step up from breadboards. Components are soldered onto the board, creating more permanent and stable connections. This makes the circuit more stable compared to a breadboard. Because they are soldered, they are also better for transport, but they still need to be handled with care.

However, perfboards can still become messy if not designed properly, and the layout is not always as clear or structured as a PCB. It can also be difficult to maintain a clean and readable design. This also requires a certain level of soldering.(Instructables, 2024)

### Sub-conclusion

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

### 3.3 Printed Circuit Boards (PCBs)

PCBs are used for final and professional designs. Components are placed and connected through a structured layout, which makes the circuit more reliable, organized, and easier to read. Because the connections are fixed, there is no risk of loose wires. PCBs also allow for a more technical and clean design, which improves both reliability and readability. PCBs are easy to transport without the worry of wires coming loose.

However, a PCB requires careful planning before making one. It is always recommended to first create and test a design on a breadboard or, if needed, a perfboard. The design must be completed in advance, because once the PCB is made, it is difficult to make changes. Therefore, it is important to ensure that the design is fully working and tested before creating the PCB.(Lotay, 2026)

### Sub-conclusion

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

## 4. Conclusion

#### summery 
To answer the main question, the research shows that breadboards, perfboards, and printed circuit boards (PCBs) all have different purposes in the development process of an electronic circuit system. Each method has its own advantages and disadvantages, depending on the intended use of the system.
##### Breadboards
Breadboards are useful for testing and experimenting because they are easy to use and modify. They are a good solution for creating prototypes and testing circuit designs. However, breadboards are not reliable for long-term use because wires can easily come loose and the circuit layout can become unclear and difficult to read.
##### Perfboards
Perfboards provide more stable and permanent connections because the components are soldered onto the board. This improves the reliability of the circuit compared to a breadboard. However, perfboards can still become messy and difficult to understand if the layout is not carefully designed.
##### Printed Circuit Boards (PCBs)
PCBs provide the most reliable and professional solution. They offer a clean, structured, and readable design with fixed connections, which reduces the risk of loose wires and connection failures. Although PCBs require careful planning and are more difficult to modify after production, they are the best choice for creating a stable, reliable, and long-term final system.
##### Conclusion
Overall, the results show that breadboards and perfboards are suitable for prototyping and testing, while a PCB is the best solution for developing a reliable and readable final system for smart city applications.

---

## 5. Recommendation



Based on the findings, the following approach is recommended for designing and realising an electronic circuit.

The first step is to create a prototype on a breadboard. A breadboard makes it possible to quickly test, build, and modify a circuit without making permanent changes. This stage is useful for experimenting with the design and identifying basic issues or mistakes early in the development process.

After the prototype has been tested and works correctly, a perfboard can be used to create a more stable and organised version of the circuit. Compared to a breadboard, a perfboard improves reliability, reduces the chance of loose connections, and provides a clearer overview of the system design.



Once the circuit has been fully tested and verified, the final step is to design and realise a PCB. A PCB provides the most reliable, compact, and professional solution for the system. Because the earlier stages were used to test and improve the design, the risk of errors in the final PCB is significantly reduced.


By following this step-by-step process — breadboard, perfboard, and finally PCB — the development process becomes more structured and reliable. This approach helps reduce errors while improving the readability, stability, and overall quality of the final system.

---

## 6. Sources


Robocraze. (2022, November 17). What is a breadboard? Working, uses, types & best practices. Robocraze. Retrieved May 9, 2026, from https://robocraze.com/blogs/post/what-is-bread-board

How to Use a Breadboard - SparkFun Learn. (n.d.). Retrieved May 9, 2026, from https://learn.sparkfun.com/tutorials/how-to-use-a-breadboard

Instructables. (2024, December 17). Using perfboard | Soldering basics. Instructables. Retrieved May 9, 2026, from https://www.instructables.com/Using-Perfboard/

Wikipedia contributors. (2026, March 1). Perfboard. Wikipedia. Retrieved May 9, 2026, from https://en.wikipedia.org/wiki/Perfboard

Lotay, D. (2026, April 15). Breadboard vs PCB: Which is best? Altimex Ltd. Retrieved May 9, 2026, from https://altimex.co.uk/blog/breadboard-vs-pcb-which-is-best/