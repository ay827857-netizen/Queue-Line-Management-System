
# Queue Line Management System – C++

A console-based Queue Line Management System developed in C++ using Object-Oriented Programming (OOP). It manages customer service lines by issuing sequential tickets, estimating waiting times, displaying ticket queues in both directions, and serving clients in FIFO order across independent queue instances.

## Features

- **Multiple Service Queues:** Create independent queue instances with custom prefixes and average service times.
- **Ticket Issuance:** Issue sequentially numbered tickets with formatted prefixes and system timestamps.
- **Waiting Time Estimation:** Calculate expected waiting times based on the number of waiting clients ahead and the average service time.
- **Queue & Ticket Display:** View queue statistics, full ticket details, and ticket sequences from right to left (`RTL`) and left to right (`LTR`).
- **Client Servicing:** Serve the next waiting client by removing the front ticket from the queue.

## Edge Cases & Validation

- **Negative Average Service Time:** Resets a negative average service time to `0` when constructing a `clsQueueLine` object.
- **Empty Queue Handling:** Prevents serving operations when the queue is empty and returns `false` from `ServeNextClient()`.
- **Non-Destructive Traversal:** Uses temporary queue and stack copies when displaying ticket sequences or listing all tickets, keeping the original queue unchanged.
- **Independent Queue Instances:** Maintains separate ticket counters, prefixes, average service times, and queue states for each `clsQueueLine` object.

## Code Organization & Architecture

The source code is organized into an application entry point, a core queue management class with a private nested ticket class, and a supporting date utility.

### Main

- **main.cpp:** Application entry point. Instantiates `PayBillsQueue` (`"A0"`, `10`) and `SubscriptionsQueue` (`"B0"`, `5`), issues tickets, displays queue information and ticket sequences, serves clients, and prints updated statistics.

### Header Files

#### Core Files

- **clsQueueLine**
  - Encapsulates queue state, including the queue prefix, total issued ticket count, average service time, and ticket collection.
  - Issues tickets, calculates served and waiting customer counts, and displays queue summaries and ticket sequences.
  - Serves the next waiting customer through `ServeNextClient()`.
  - Contains the private nested `clsTicket` class and stores tickets in a `std::queue<clsTicket>`.

- **clsTicket (Nested Class inside `clsQueueLine`)**
  - Represents an individual ticket with its issue date and time, prefix, ticket number, number of waiting clients at creation, and average service time.
  - Generates the formatted ticket code through `Prefix()` and calculates expected waiting time through `ExpectedServeTime()`.

#### Lib Files

- **clsDate**
  - Provides date and time utility functionality.
  - The queue system uses `GetSystemDateTimeString()` to retrieve the current system date and time when a ticket is created.

### Additional Support Files

- **clsString**
  - A supporting string utility header included in the project's library set.
  - Its general-purpose string manipulation functions are not directly used by the queue management operations.

## Implementation Details

- **Numeric Types:** Uses `short` for ticket numbers, customer counts, average service time, and expected waiting time.
- **File Handling:** No file I/O or persistent file streams are used.
- **Collections:** Uses `std::queue<clsTicket>` for FIFO ticket storage and a temporary `std::stack<clsTicket>` in `PrintTicketsLineLTR()` to reverse the display order.
- **Ticket Formatting:** Combines the queue prefix and ticket number to generate the ticket code.
- **Waiting Time Calculation:** Calculates expected waiting time by multiplying the average service time by the number of waiting clients recorded when the ticket is issued.
- **Queue Statistics:** Calculates served customers by subtracting the current waiting count from the total number of issued tickets.
- **Date & Time:** Records the system date and time when each ticket is created.

## Data Storage

The application stores queue data in memory during runtime using standard containers rather than external files or a database.

| **File / Storage** | **Purpose** |
|---|---|
| `std::queue<clsTicket>` | Holds waiting tickets in FIFO order for each `clsQueueLine` instance. |

All queue and ticket information is temporary and is lost when the application terminates.

## Technologies & Tools

- **Programming Language:** C++
- **Standard Library:** C++ Standard Library (STL), including `std::queue` and `std::stack`.
- **IDE:** Visual Studio

## Requirements

- Windows
- Visual Studio with the **Desktop development with C++** workload.

## Installation & How to Run

1. Clone or download the repository.
2. Open `QueueLineManagementSystem.sln` in Visual Studio.
3. Select a build configuration and platform (such as `Debug` and `x64`).
4. Build the solution.
5. Run the application.

**Note:** Ensure the required project headers and supporting library dependencies, including `clsDate.h`, are present so the solution builds correctly.

## Usage

1. Launch the console application.
2. The program creates two predefined service queues:
   - **Pay Bills:** Prefix `"A0"`, average service time of `10`.
   - **Subscriptions:** Prefix `"B0"`, average service time of `5`.
3. The application executes the following operations:
   - **Ticket Issuance & Information:** Issues tickets and displays queue statistics through `PrintInfo()`.
   - **Ticket Sequence Display:** Displays ticket lines in `RTL` and `LTR` order.
   - **Waiting Tickets:** Displays the details of all currently waiting tickets through `PrintAllTickets()`.
   - **Client Servicing:** Calls `ServeNextClient()` for each queue and displays the updated statistics.
4. The program finishes after completing the predefined demonstration.

## Project Purpose

Built to practice C++ Object-Oriented Programming, class encapsulation, nested classes, and the practical use of `std::queue` and `std::stack` through a console-based customer service simulation.

---

*Note: Educational simulation only; not intended for production queue management systems.*
