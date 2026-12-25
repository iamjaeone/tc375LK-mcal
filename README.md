# AUTOSAR MCAL drivers for Infineon TC375

Six MCAL drivers in C for the AURIX TC375 Lite Kit, written from the user manual and the AUTOSAR specification. They use no vendor libraries and no code generator.

Personal project, October to December 2025.

## Drivers

| Driver | Hardware | Main functions |
| --- | --- | --- |
| PWM | GTM ATOM | `Pwm_SetDutyCycle`, `Pwm_SetPeriodAndDuty`, `Pwm_SetOutputToIdle` |
| ADC | EVADC | `Adc_SetupResultBuffer`, `Adc_StartGroupConversion`, `Adc_ReadGroup` |
| CAN | MCMCAN | `Can_Write`, `Can_SetBaudrate`, `Can_EnableControllerInterrupts` |
| DIO | Ports | `Dio_ReadChannel`, `Dio_WriteChannel`, `Dio_FlipChannel` |
| PORT | Ports | `Port_SetPinDirection`, `Port_SetPinMode` |
| MCU | Reset | `Mcu_GetResetReason`, `Mcu_PerformReset` |

This is part of each AUTOSAR API, not all of it. There is no CanIf layer, so received CAN frames are not passed up.

## Checked on the board

- Compared register values in the debugger with pin voltages on a multimeter, one driver at a time.
- Sent and received CAN messages with PCAN-View.

## How it is built

For each API, I read the AUTOSAR specification, then found the registers it needs in the TC375 user manual.

Each driver has two layers:

- `Pwm.c` has the AUTOSAR API and its error checks.
- `Pwm_LLD.c` reads and writes the registers.

The other drivers follow the same pattern.

## Code

This repository has the driver and configuration sources only, not a complete project you can build.

| Path | Contents |
| --- | --- |
| `Static_Code/Modules/mcal` | Drivers, with the AUTOSAR specification for each |
| `Static_Code/Modules/service/det` | Default Error Tracer |
| `Generated/Mcal_Output` | Configuration, written by hand |
