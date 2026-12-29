<div align="center">

# **Quicky-Clicky**

</div>

Quick Clicky is a quick, fun project inspired by the infamous clickies spread all over my high school. However, unlike those, my project has some functions along with aesthetics. The project is in a keychain form factor equipped with a microcontroller, enabling the switches to have a function. The scope of this project was to be quick, fun, and cheap. 

<div align="center">

<img width="1000" height="750" alt="Banner" src="https://github.com/Gusus169/Quicky-Clicky/blob/main/assets/Render5.png" />


<table>   
  <tr>
    <td>
<img width="900" height="550" alt="Blue" src="https://github.com/Gusus169/Quicky-Clicky/blob/main/assets/Render2.png" />
        </td>
     <td>
<img width="900" height="550" alt="Purple" src="https://github.com/Gusus169/Quicky-Clicky/blob/main/assets/Render3.png" />
 </td>
      <td>
<img width="900" height="550" alt="Red" src="https://github.com/Gusus169/Quicky-Clicky/blob/main/assets/Render4.png" />
 </td>   
  </tr>
  </table>

  

   
## **Key Features**

</div>

- **Keychain form factor** - The goal was to make it as compact as possible, so it used just a tiny bit more space than the three switches themselves.
- **3 Customisable switches** [e.g., Ctrl+C, Ctrl+V & Enter]
- **USB-C**
- **CH552G** Microcontroller
- **RGB LEDs** – Three individually addressable LEDs, one below each switch, capable of independent animations.
- **Separate single-color LEDs** - Present below each switch, powered by a Coin Battery; Turned off when USB is plugged in.
  

<div align="center">

  
## Schematic

<img width="1000" height="750" alt="Schematic" src="https://github.com/Gusus169/Quicky-Clicky/blob/main/assets/Schematic.png" />

## PCB Routing

<table>   
  <tc>
    <td>
<img width="250" height="750" alt="Front Copper" src="https://github.com/Gusus169/Quicky-Clicky/blob/main/assets/Front_copper.png" />
        </td>
     <td>
<img width="250" height="750" alt="Back Copper" src="https://github.com/Gusus169/Quicky-Clicky/blob/main/assets/Back_Copper.png" />
 </td>
  </tc>
  </table>

</div>

## BOM

|Comment|Designator|LCSC|Quantity|Price|Links|
|-------|----------|-----|--------|-----|-----|
|100kΩ Resistor|R11|C25803|1|0.16|[Link](https://www.lcsc.com/product-detail/C25803.html)|
|100nF Capacitor|C2,C3,C4,C5,C6|C15725|5|0.36|[Link](https://www.lcsc.com/product-detail/C15725.html)|
|1N4148W Diode|D4,D5,D6,D7|C2128|4|0.50|[Link](https://www.lcsc.com/product-detail/C2128.html)|
|330Ω Resistor|R3|C23138|1|0.14|[Link](https://www.lcsc.com/product-detail/C23138.html)|
|4.7kΩ Resistor |R5,R6,R7|C99782|3|0.14|[Link](https://www.lcsc.com/product-detail/C99782.html)|
|4.7uF Capacitor|C1|C19666|1|0.12|[Link](https://www.lcsc.com/product-detail/C19666.html)|
|47kΩ Resistor|R10,R8,R9|C25819|3|0.34|[Link](https://www.lcsc.com/product-detail/C25819.html)|
|5.1kΩ Resistor|R1,R2|C23186|2|0.15|[Link](https://www.lcsc.com/product-detail/C23186.html)|
|AO3401A (P-Channel MOSFET)|Q1|C15127|1|0.40|[Link](https://www.lcsc.com/product-detail/C15127.html)|
|CH552G (MCU)|U1|C111292|1|0.62|[Link](https://www.lcsc.com/product-detail/C111292.html)|
|LED Diode|D1,D2,D3|C19171390|3|0.60|[Link](https://www.lcsc.com/product-detail/C19171390.html)|
|SK6812MINI-E RGB LED|LED1,LED2,LED3|C5149201|3|0.41|[Link](https://www.lcsc.com/product-detail/C5149201.html)|
|MY-1220-03-R (Battery Holder)|U2|C964819|1|0.73|[Link](https://www.lcsc.com/product-detail/C964819.html)|
|USB_C_Receptacle_USB2.0_14P (USB-C)|J1|C165948|1|0.87|[Link](https://www.lcsc.com/product-detail/C165948.html)|
|SW_Push (Keyboard Switches)|SW1,SW2,SW3|-|3|~5-10|[Link](https://www.aliexpress.us/item/3256812278064118.html)|
|Keycaps | - |-|3|2.75 |[Link](https://www.aliexpress.us/item/3256813669348584.html)|
|CR 1220 Coin Battery | - |-|1|3.08  |[Link](https://www.aliexpress.us/item/3256813669348584.html)|
|PCB|-|-|-|4.10|[Link](https://cart.jlcpcb.com/)|
||||Total Cost|~$20.47-25.47|




## License

Apache License 2.0
