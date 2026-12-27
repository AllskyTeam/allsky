# Pulse Width Modulation (PWM)

PWM (Pulse Width Modulation) is a method of controlling the power delivered to a device—such as a fan or a dew heater—by rapidly switching the power on and off instead of reducing the voltage.

For a fan, PWM allows you to control the speed. The controller sends a square-wave signal (often at a fixed frequency), and by changing the duty cycle (the percentage of time the signal is “on” during each cycle), the fan receives more or less average power:

  - Low duty cycle → fan spins slowly
  - High duty cycle → fan spins faster
  - 100% duty cycle → full speed

For a dew heater, PWM controls the amount of heat produced. Rather than running continuously, the heater is turned on and off many times per second:

  - Low duty cycle → gentle warming (prevents dew with minimal power)
  - Higher duty cycle → more heat
  - 100% duty cycle → maximum heating

Why PWM is used instead of lowering voltage

  - More efficient: Less energy wasted as heat in the controller
  - Better control: Fine-grained adjustment of speed/temperature
  - Consistent performance: Devices still receive full voltage during “on” pulses
  - Reduced stress: Especially important for fans that may stall at low voltages

In short, PWM lets you precisely and efficiently control output power without sacrificing performance or wasting energy.

# Which pins should you use

Any GPIO pin thats free. If you have Hardware PWM enabled then either remove it or avoid the pins its configured for

## Hardware Warning { data-toc-label="Hardware Warning" }

> **Never connect a fan or heater directly to a GPIO pin.**

Always use:

- A logic-level **N-channel MOSFET** (for heaters)  
- A suitable **fan driver** or transistor  
- A flyback diode (for inductive loads such as motors)
