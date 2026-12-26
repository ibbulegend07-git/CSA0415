# Task 08 – CPU States and Protection

## 1. User Mode and Kernel Mode

The operating system uses two CPU modes to protect the metro system.

**User Mode:**
- Used by normal applications.
- Applications cannot directly access hardware or execute privileged instructions.
- They must request operating-system services through system calls.

**Kernel Mode:**
- Used by the operating-system kernel.
- Allows access to hardware, memory management and I/O devices.
- Can execute privileged instructions.

A hardware mode bit identifies the current CPU mode. When a system call or interrupt occurs, the processor switches to kernel mode. After the operation, it returns to user mode.

## 2. Privileged Instructions

Privileged instructions are operations that only the operating system can execute in kernel mode.

Examples:
- Disabling or enabling interrupts.
- Halting the processor.
- Changing memory-management settings.
- Directly controlling certain hardware devices.

These restrictions prevent ordinary applications from interfering with train-control operations.

## 3. Interrupts, Traps and Timer Interrupts

**Interrupts:** Hardware signals that inform the processor that a device needs attention. For example, a brake sensor can generate an interrupt when it detects a hazard.

**Traps:** Software-generated events caused by system calls or exceptions such as division by zero.

**Timer Interrupt:** A periodic signal that allows the operating system to regain CPU control, manage scheduling and prevent a program from occupying the processor indefinitely.

For the metro train-control unit, interrupts allow urgent sensor signals to receive immediate attention.

## 4. Risk of Allowing Any Program to Disable Interrupts or Halt the CPU

If every program could disable interrupts, a faulty or malicious application could prevent the processor from receiving brake-sensor signals.

If a program could halt the processor, the train-control system might stop responding to critical events.

Possible consequences include:
- Delayed emergency braking.
- Loss of communication with sensors.
- Failure to respond to safety events.
- Increased risk to passengers.

Therefore, these instructions must be restricted to trusted kernel-level code.

## 5. Memory Protection Using Base and Limit Registers

Base and limit registers protect one program's memory from another.

- The base register stores the starting address of a program's memory area.
- The limit register specifies the permitted size of that area.
- The processor checks memory accesses against these boundaries.
- An invalid access causes a protection exception.

Modern systems commonly use paging hardware. Each process receives its own virtual address space, and page tables control which memory locations it can access.

This prevents passenger-information applications or other programs from accessing the train-control program's protected memory.

## 6. Polling Versus Interrupt-Driven Input

If the brake sensor is checked using polling every 5 milliseconds, a hazard occurring immediately after a check may remain unnoticed for almost 5 milliseconds.

With an interrupt latency of approximately 20 microseconds:

5 milliseconds = 5,000 microseconds

20 microseconds = 0.02 milliseconds

The interrupt latency is approximately 250 times shorter than the polling interval.

**Polling disadvantages:**
- Wastes CPU time repeatedly checking the sensor.
- Consumes more power.
- Can delay hazard detection by almost 5 milliseconds.

**Interrupt advantages:**
- Notifies the processor when the sensor needs attention.
- Reduces unnecessary CPU activity.
- Provides faster hazard notification.

## 7. Evaluation and Conclusion

Interrupt-driven input is more suitable for the metro's brake-sensor system than polling. The train-control unit must use a real-time operating system with predictable response times.

Hardware-supported CPU modes, privileged instructions and memory protection prevent ordinary programs from interfering with safety-critical operations.

The complete emergency-braking response must still be verified to remain within the required 5-millisecond deadline, including interrupt handling and brake activation.
