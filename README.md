[![Review Assignment Due Date](https://classroom.github.com/assets/deadline-readme-button-22041afd0340ce965d47ae6ef1cefeee28c7c493a6346c4f15d667ab976d596c.svg)](https://classroom.github.com/a/HDnm-mFg)

# ws5-rtos-skeleton

* Name: Chengzhi Huan
* GitHub username: huancz
* GitHub Repository URL: [URL](https://github.com/upenn-embedded/ws5-f25-rtos-huancz0)
* Description of hardware: (embedded hardware, laptop, etc) Laptop， MCU


**Part A: Scheduling & FreeRTOS**

**(R1) Why would an RTOS be required or useful for a system? How is it different from other operating systems?**

RTOS is a type of computer operating system designed to be small and deterministic. It is useful when a system needs predictable, timely responses to external events.

Unlike general-purpose OSes, RTOS guarantees task execution within strict time limits. Tasks are scheduled by priority. RTOS is lightweight and ideal for resource-constrained devices.


**(R2) Where are the CPU clock and Tick rate configured? Does a 16MHz tick rate sound reasonable? Why or why not?**

Configured in: FreeRTOSConfig.h

configCPU_CLOCK_HZ

configTICK_RATE_HZ

No. That would mean 16 million ticks per second. Typical tick rates are 100–1000Hz.


**(R3) Briefly explain the purpose of each of the three main files (tasks.c, queue.c, and list.c).**

tasks.c: Core task management.

queue.c: Implements queues, semaphores, and mutexes for inter-task communication and synchronization.

list.c: Manages linked lists used by the scheduler.


**(R4) What are the possible task states? What transitions are possible? (You may attach a diagram, such as a finite state machine).**

States:

* Ready: Waiting to be scheduled.
* Running: Currently executing.
* Blocked: Waiting for an event or timeout.
* Suspended: Explicitly paused, not eligible to run.
* Deleted: Task has been removed.

Transitions:

* Running → Blocked (e.g., vTaskDelay())
* Running → Suspended (e.g., vTaskSuspend())
* Blocked → Ready (event or timeout occurs)
* Suspended → Ready (via vTaskResume())

![1762916718609](image/README/1762916718609.png)


**(R5) Which has a higher priority, a task with priority number “5” or a task with priority number “1”?**

priority 5 > priority 1


**(R6) What is the required function prototype for all “task” functions (What does each “task” function look like)? What are the parameters needed to create a task?**

void vTaskFunction(void *pvParameters);

Parameters to create a task (xTaskCreate()):

* Task function pointer
* Task name
* Stack depth
* Parameters to pass
* Priority
* Task handle

**(R7) What is the idle task? Is it necessary?**

A system-created task that runs when no other task is ready.

Is it necessary:

 Yes. It ensures the CPU is never idle and handles cleanup of deleted tasks.


 **(R8) TaskA is ready and has a priority of 0. It can use as much CPU as is available and assume it is the only task available other than the idle task. What percent of the time would it run?**

100% CPU time


 **(R9) What does vTaskDelay() do, and how is it different from vTaskSuspend()? From vTaskDelayUntil()?**

vTaskDelay(): Blocks task for a relative time.

vTaskSuspend(): Suspends indefinitely until resumed.

vTaskDelayUntil(): Delays until an absolute tick count.


 **(R10) What are software timers? Give an example of where a software timer would be useful.**

RTOS-managed timers that call a callback after a set time.

Example: Turn off an LED 5 seconds after it was turned on.


**(R11) What are some ways that can help prevent stack overflow in FreeRTOS?**

* Use configCHECK_FOR_STACK_OVERFLOW
* Keep tasks lean
* Allocate sufficient stacks size


 **(R12) How does the scheduler “block” tasks and cause them to be removed from the ready list until an event has occurred?**

Scheduler removes a task from the ready list when it:

Calls vTaskDelay(), xQueueReceive().

Waits for an event or timeout


 **(R13) In the creation of the tasks the usStackDepth is described to be “the number of words (not bytes!) to allocate for use as the task’s stack”. In their example, a 16 bits wide stack with an assigned depth of 100 means 200 bytes will be allocated for use. How did they get 200?**

usStackDepth = 100 words

On a 16-bit system: 1 word = 2 bytes

So: 100 words × 2 bytes = 200 bytes


**Part B: Implementation**

**(R14) What is the tick rate here? I.e.About how many seconds does the scheduler throw an interrupt and consider all tasks “ready” to run? FreeRTOSBoardDefs.h may be helpful here.**

From FreeRTOSBoardDefs.h:

#define configTICK_RATE_HZ  ( (TickType_t)( (uint32_t)128000 >> (portUSE_WDTO + 11) ) )

#define portUSE_WDTO        WDTO_15MS  // WDTO_15MS = 0

So:

Tick rate = 128000 / 2^11 = 62.5Hz, every 16 ms, the FreeRTOS scheduler wakes up, checks task states, and potentially switches context.


**(R15) Why are we using the Watchdog Timer (WDT) on board to support task scheduling?**

Watchdog Timer (WDT) is used to generate periodic interrupts for the RTOS tick, and helps maintain consistent task scheduling.


**(R16) Is the task set above RM schedulable? Show your work. Draw out the scheduling diagram. If it is not schedulable, adjust Task B’s CPU time to make the set RM schedulable.**

𝑈𝐴=150/750=0.2,

𝑈𝐵=300/1200=0.25,

𝑈𝐶=450/1500=0.3

𝑈total=0.2+0.25+0.3=0.75,  the taskset is RM schedulable.

![1762916973191](image/README/1762916973191.png)

Task A: Highest
priority

Task B: Medium
priority

Task C: Lowest
priority


**(R17) Measure the duty cycle of each task. Is it what you expected? If not, why is there a discrepancy? (Hint: It could have something to do with the vTaskDelayUntil() function. There is more than one possible answer here.)**

Task A → 159.55ms / 884.58ms → 18%（20% ）

Task B → 332.59ms / 1403.76ms→ 23.7%（25%）

Task C → 505.67ms / 1788.35ms → 28.28%（30%）

Duty is smaller than expected.

vTaskDelayUntil () schedules the next wake time relative to the original  timestamp. If tasks overrun or be blocked, the next release still targets the absolute schedule, which can compress the on-time relative to the measured period.

![]()**(I1) Attach an image from the oscilloscope/logic analyzer.**

![1762917241197](image/README/1762917241197.png)


**(R18) How does this affect the schedule? Do any tasks miss their deadlines?** 

How does this affect the schedule:

vTaskDelayUntil(): Keeps absolute times. Tasks may start late but stay aligned to schedule. Higher‑priority tasks can delay lower ones.

UART overhead: Slow prints skew timing, pushing off‑events later.

Do tasks miss deadlines:

U=0.75 < 0.78 no deadline misses.

So, discrepancies cause jitter/duty cycle distortion, not missed deadlines.


**(C1) Save the main file for this section as “partb1.c” when you are ready to submit.**


**(R19) How does this affect the schedule? Do any tasks miss their deadlines?**

Task A → 262.67ms / 842.29ms → 31%（20% ）

Task B → 525.33ms / 842.30ms→ 62.4%（25%）

Task C → 2.56s / 9.53s → 26.86%（30%）

U = 0.31+0.624+0.2686 = 1.203 > 1, which means the CPU is overloaded and cannot complete all tasks on time. Tasks will miss their deadlines.

**(C2) Save the main file for this section as “partb2.c” when you are ready to submit.**
