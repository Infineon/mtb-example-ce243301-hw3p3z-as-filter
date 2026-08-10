# PSOC&trade; Control C3 MCU: HW3P3Z as LPF

This code example applies to PSOC&trade; Control C3M6 MCUs. It demonstrates ADC, hardware filter, and DAC operation together.

In this code example, a sine wave is generated using the DAC by updating the DAC output from a TCPWM ISR. Along with that, the frequency of the sine wave will be modulated using a potentiometer on the evaluation kit (EVAL). This sine wave is fed to the ADC to HW3P3Z filter and then to DAC. The HW3P3Z filter is configured as a low-pass filter with a cutoff frequency of 1 kHz and the sampling frequency is 100KHz.

A TCPWM channel configured as PWM is used to trigger ADC conversion on its terminal count. The PWM triggers ADC conversion at regular intervals. Data movement from ADC to the HW filter happens through the dedicated datapath. The HW filter processes the data. On completion of the processing, it triggers a DMA channel. The DMA channel move the filter output to the DAC input buffer.

You can monitor the source sine wave and filtered sine wave using an oscilloscope. By rotating potentiometer, the output frequency can be varied, and the filtered amplitude decreases when the signal crosses the 1 kHz cutoff frequency. The CPU prints the instantaneous frequency on the UART console so that you can monitor the amplitude change along with the frequency.

[View this README on GitHub.](https://github.com/Infineon/mtb-example-ce243301-hw3p3z-as-filter)

[Provide feedback on this code example.](https://yourvoice.infineon.com/jfe/form/SV_1NTns53sK2yiljn?Q_EED=eyJVbmlxdWUgRG9jIElkIjoiQ0UyNDMzMDEiLCJTcGVjIE51bWJlciI6IjAwMi00MzMwMSIsIkRvYyBUaXRsZSI6IlBTT0MmdHJhZGU7IENvbnRyb2wgQzMgTUNVOiBIVzNQM1ogYXMgTFBGIiwicmlkIjoic29vcmFqLmtvb3poYW1wYXJhbWJpbHN1YnJhbWFuaWFuQGluZmluZW9uLmNvbSIsIkRvYyB2ZXJzaW9uIjoiMS4wLjAiLCJEb2MgTGFuZ3VhZ2UiOiJFbmdsaXNoIiwiRG9jIERpdmlzaW9uIjoiTUNEIiwiRG9jIEJVIjoiSUNXIiwiRG9jIEZhbWlseSI6IlBTT0MifQ==)


## Requirements

- [ModusToolbox&trade;](https://www.infineon.com/modustoolbox) v3.8 or later
- Board support package (BSP) minimum required version for:
   - KIT_PSC3M6_EVAL: v1.0.0
- Programming language: C
- Associated parts: [PSOC&trade; Control C3 MCU](https://www.infineon.com/products/microcontroller/32-bit-psoc-arm-cortex/32-bit-psoc-control-arm-cortex-m33-mcu) parts


## Supported toolchains (make variable 'TOOLCHAIN')

- GNU Arm&reg; Embedded Compiler v14.2.1 (`GCC_ARM`) – Default value of `TOOLCHAIN`
- Arm&reg; Compiler v6.22 (`ARM`)
- IAR C/C++ Compiler v9.70.4 (`IAR`)


## Supported kits (make variable 'TARGET')

- [PSOC&trade; Control C3M6 Evaluation Kit](https://www.infineon.com/evaluation-board/KIT-PSC3M6-EVAL) (`KIT_PSC3M6_EVAL`)


## Hardware setup 

This example uses the board's default configuration. See the kit user guide to ensure that the board is configured correctly. To feed the source DAC output to the ADC in the filter path, a jumper wire needs to be connected from DAC 0 output(AN_A5) to ADC Sampler 1 input(AN_A1). Connect an oscilloscope to the DAC 1 output(AN_B5).


## Software setup

See the [ModusToolbox&trade; tools package installation guide](https://www.infineon.com/ModusToolboxInstallguide) for information about installing and configuring the tools package.

Install a terminal emulator if you do not have one. Instructions in this document use [Tera Term](https://teratermproject.github.io/index-en.html).

Install ModusToolbox&trade; Power Suite from Infineon Developer Center.

## Using the code example


### Create the project

The ModusToolbox&trade; tools package provides the Project Creator as both a GUI tool and a command line tool.

<details><summary><b>Use Project Creator GUI</b></summary>

1. Open the Project Creator GUI tool

   There are several ways to do this, including launching it from the dashboard or from inside the Eclipse IDE. For more details, see the [Project Creator user guide](https://www.infineon.com/ModusToolboxProjectCreator) (locally available at *{ModusToolbox&trade; install directory}/tools_{version}/project-creator/docs/project-creator.pdf*)

2. On the **Choose Board Support Package (BSP)** page, select a kit supported by this code example. See [Supported kits](#supported-kits-make-variable-target)

   > **Note:** To use this code example for a kit not listed here, you may need to update the source files. If the kit does not have the required resources, the application may not work

3. On the **Select Application** page:

   a. Select the **Application(s) Root Path** and the **Target IDE**

      > **Note:** Depending on how you open the Project Creator tool, these fields may be pre-selected for you

   b. Select this code example from the list by enabling its check box

      > **Note:** You can narrow the list of displayed examples by typing in the filter box

   c. (Optional) Change the suggested **New Application Name** and **New BSP Name**

   d. Click **Create** to complete the application creation process

</details>


<details><summary><b>Use Project Creator CLI</b></summary>

The 'project-creator-cli' tool can be used to create applications from a CLI terminal or from within batch files or shell scripts. This tool is available in the *{ModusToolbox&trade; install directory}/tools_{version}/project-creator/* directory.

Use a CLI terminal to invoke the 'project-creator-cli' tool. On Windows, use the command-line 'modus-shell' program provided in the ModusToolbox&trade; installation instead of a standard Windows command-line application. This shell provides access to all ModusToolbox&trade; tools. You can access it by typing "modus-shell" in the search box in the Windows menu. In Linux and macOS, you can use any terminal application.

The following example clones the "[HW3P3Z Filter as LPF](https://github.com/Infineon/mtb-example-ce243301-hw3p3z-as-filter)" application with the desired name "3P3ZFilterAsLPF" configured for the *KIT_PSC3M6_EVAL* BSP into the specified working directory, *C:/mtb_projects*:

   ```
   project-creator-cli --board-id KIT_PSC3M6_EVAL --app-id mtb-example-ce243301-hw3p3z-as-filter --user-app-name 3P3ZFilterAsLPF --target-dir "C:/mtb_projects"
   ```

The 'project-creator-cli' tool has the following arguments:

Argument | Description | Required/optional
---------|-------------|-----------
`--board-id` | Defined in the <id> field of the [BSP](https://github.com/Infineon?q=bsp-manifest&type=&language=&sort=) manifest | Required
`--app-id`   | Defined in the <id> field of the [CE](https://github.com/Infineon?q=ce-manifest&type=&language=&sort=) manifest | Required
`--target-dir`| Specify the directory in which the application is to be created if you prefer not to use the default current working directory | Optional
`--user-app-name`| Specify the name of the application if you prefer to have a name other than the example's default name | Optional

<br>

> **Note:** The project-creator-cli tool uses the `git clone` and `make getlibs` commands to fetch the repository and import the required libraries. For details, see the "Project creator tools" section of the [ModusToolbox&trade; tools package user guide](https://www.infineon.com/ModusToolboxUserGuide) (locally available at {ModusToolbox&trade; install directory}/docs_{version}/mtb_user_guide.pdf).

</details>


### Open the project

After the project has been created, you can open it in your preferred development environment.


<details><summary><b>Eclipse IDE</b></summary>

If you opened the Project Creator tool from the included Eclipse IDE, the project will open in Eclipse automatically.

For more details, see the [Eclipse IDE for ModusToolbox&trade; user guide](https://www.infineon.com/MTBEclipseIDEUserGuide) (locally available at *{ModusToolbox&trade; install directory}/docs_{version}/mt_ide_user_guide.pdf*).

</details>


<details><summary><b>Visual Studio (VS) Code</b></summary>

Launch VS Code manually, and then open the generated *{project-name}.code-workspace* file located in the project directory.

For more details, see the [Visual Studio Code for ModusToolbox&trade; user guide](https://www.infineon.com/MTBVSCodeUserGuide) (locally available at *{ModusToolbox&trade; install directory}/docs_{version}/mt_vscode_user_guide.pdf*).

</details>


<details><summary><b>Arm&reg; Keil&reg; µVision&reg;</b></summary>

Double-click the generated *{project-name}.cprj* file to launch the Keil&reg; µVision&reg; IDE.

For more details, see the [Arm&reg; Keil&reg; µVision&reg; for ModusToolbox&trade; user guide](https://www.infineon.com/MTBuVisionUserGuide) (locally available at *{ModusToolbox&trade; install directory}/docs_{version}/mt_uvision_user_guide.pdf*).

</details>


<details><summary><b>IAR Embedded Workbench</b></summary>

Open IAR Embedded Workbench manually, and create a new project. Then select the generated *{project-name}.ipcf* file located in the project directory.

For more details, see the [IAR Embedded Workbench for ModusToolbox&trade; user guide](https://www.infineon.com/MTBIARUserGuide) (locally available at *{ModusToolbox&trade; install directory}/docs_{version}/mt_iar_user_guide.pdf*).

</details>


<details><summary><b>Command line</b></summary>

If you prefer to use the CLI, open the appropriate terminal, and navigate to the project directory. On Windows, use the command-line 'modus-shell' program; on Linux and macOS, you can use any terminal application. From there, you can run various `make` commands.

For more details, see the [ModusToolbox&trade; tools package user guide](https://www.infineon.com/ModusToolboxUserGuide) (locally available at *{ModusToolbox&trade; install directory}/docs_{version}/mtb_user_guide.pdf*).

</details>


## Operation

1. Connect the board to your PC using the provided USB cable through the Debug USB connector on the board

2. Open a terminal program and select the Virtual COM port. Set the serial port parameters to 8N1 and 115200 baud

3. Program the board using one of the following:

   <details><summary><b>Using Eclipse IDE</b></summary>

      1. Select the application project in the Project Explorer

      2. In the **Quick Panel**, scroll down, and click **\<Application Name> Program (KitProg3_MiniProg4)** or **\<Application Name> Program (JLink)**
   </details>


   <details><summary><b>In other IDEs</b></summary>

   Follow the instructions in your preferred IDE

   </details>


   <details><summary><b>Using CLI</b></summary>

     From the terminal, execute the `make program` command to build and program the application using the default toolchain to the default target. The default toolchain is specified in the application's Makefile but you can override this value manually:
      ```
      make program TOOLCHAIN=<toolchain>
      ```

      Example:
      ```
      make program TOOLCHAIN=GCC_ARM
      ```
   </details>

4. After programming, the application starts automatically. Confirm that "PSOC Control C3: HW3P3Z as a low pass filter" is displayed on the UART terminal

   **Figure 1. Terminal output on program startup**

   ![](images/terminal-print.png)

5. Connect an oscilloscope to pin AN_B5 and observe the filtered sine-wave output

6. Rotate the onboard potentiometer to change the source sine-wave frequency and observe the effect on the filtered output

## Debugging

You can debug the example to step through the code.


<details><summary><b>In Eclipse IDE</b></summary>

Use the **\<Application Name> Debug (KitProg3_MiniProg4)** or **\<Application Name> Debug (JLink)** configuration in the **Quick Panel**. For details, see the "Program and debug" section in the [Eclipse IDE for ModusToolbox&trade; user guide](https://www.infineon.com/MTBEclipseIDEUserGuide).


</details>


<details><summary><b>In other IDEs</b></summary>

Follow the instructions in your preferred IDE.

</details>


## Design and implementation

This code example demonstrates the capabilities of the PSOC&trade; Control C3M6 HW3P3Z filter to process ADC output without CPU intervention and the HW3P3Z filter working as a low pass filter. 

The code example has two components, one for generating the sine wave with variable frequency and another one for filtering the sine wave.

The DAC 0 is used for generating the sine wave. The sine wave is generated using a look up table. The TCPWM[0] Group[0] Counter[0] is used for generating interrupts for the sine wave. It generates interrupts to CPU in frequent intervals and inside the interrupt service routine the look up table data is written to the DAC 0 input buffer. To change the frequency of the sine wave, potentiometer on the EVAL is used. ADC muxed sampler 12 is used for that. Inside the PWM ISR, the ADC is triggered and in the next interrupt the value is read. Based on the ADC value, the PWM period is varied and variable frequency is achieved.

The ADC Sampler 1 is used in the filter path. This ADC is triggered in regular intervals using the timer TCPWM[0] Group[0] Channel[1]. On the completion of the ADC processing the data is moved to the HW3P3Z filter through the HW path. Data movement from ADC to the HW Filter triggers the data processing. Completion of HW3P3Z filter processing triggers a DMA channel for data movement. DMA Channel 0 moves the output data from the HW3P3Z filter to the DAC 1 input buffer to produce the analog output. 

Use an external wire on the EVK to connect the generated sine wave to the filter-path input. If the potentiometer is rotated, the sine-wave frequency varies from 100 Hz to 10 kHz. When the frequency approches 1000 Hz, observe that the filter output amplitude comes down due to the configured cutoff frequency. Use an oscilloscope to monitor DAC 0 output for the source sine wave and DAC 1 output for the filtered sine wave.

**Figure 2** shows the sine wave generated and the filtered sine wave. 

**Figure 2. Output waveform**

![](images/output_sinewave.png)

### Resources and settings

**Table 1. Application resources**

 Resource  |  Alias/object     |    Purpose
 :-------- | :-------------    | :------------
 UART (PDL)| cy_retarget_io_uart_obj| UART object used by Retarget-IO for the Debug UART port
 TCPWM[0] Group[0] Counter[0] (PDL)| SINE_INTR_PWM | Source sine wave generation
 TCPWM[0] Group[0] Counter[1] (PDL)| FILT_TRIG_PWM | Filter path ADC trigger
 DAC 0 (PDL)| DAC_SOURCE | Source signal generation
 DAC 1 (PDL)| DAC_FILTERED | Filtered signal output
 HW3P3Z 0 (PDL)| LPF | Low pass filter
 ADC Sampler 1 (PDL)| ADC_SOURCE | Reading source signal
 ADC Sampler 12 (PDL)| ADC_POT | Reading potentiomer signal
 DMA Channel 0 (PDL) | DMA | Moving data from LPF to DAC
<br>


## Related resources

Resources  | Links
-----------|----------------------------------
Documentation | [PSOC&trade; Control C3 MCU documents](https://documentation.infineon.com/psoccontrolc3/docs/kfc1732622054982)
Development kits | [PSOC&trade; Control C3 development kits](https://documentation.infineon.com/psoccontrolc3/docs/yyw1732688626489)
Tools, BSPs, libraries, and code examples | [ModusToolbox&trade;](https://documentation.infineon.com/modustoolbox/) – ModusToolbox&trade; software is a collection of easy-to-use libraries and tools enabling rapid development with Infineon MCUs for applications ranging from wireless and cloud-connected systems, edge AI/ML, embedded sense and control, to wired USB connectivity using PSOC&trade; Industrial/IoT MCUs, AIROC&trade; Wi-Fi and Bluetooth&reg; connectivity devices, XMC&trade; Industrial MCUs, and EZ-USB&trade;/EZ-PD&trade; wired connectivity controllers. ModusToolbox&trade; incorporates a comprehensive set of BSPs, HAL, libraries, configuration tools, and provides support for industry-standard IDEs to fast-track your embedded application development

<br>


## Other resources

Infineon provides a wealth of data at [www.infineon.com](https://www.infineon.com) to help you select the right device, and quickly and effectively integrate it into your design.


## Document history

Document title: *CE243301* – *PSOC&trade; Control C3 MCU: HW3P3Z as LPF*

 Version | Description of change
 ------- | ---------------------
 1.0.0   | New code example
<br>


All referenced product or service names and trademarks are the property of their respective owners.

The Bluetooth&reg; word mark and logos are registered trademarks owned by Bluetooth SIG, Inc., and any use of such marks by Infineon is under license.

PSOC&trade;, formerly known as PSoC&trade;, is a trademark of Infineon Technologies. Any references to PSoC&trade; in this document or others shall be deemed to refer to PSOC&trade;.

---------------------------------------------------------

(c) 2026, Infineon Technologies AG, or an affiliate of Infineon Technologies AG. All rights reserved.
This software, associated documentation and materials ("Software") is owned by Infineon Technologies AG or one of its affiliates ("Infineon") and is protected by and subject to worldwide patent protection, worldwide copyright laws, and international treaty provisions. Therefore, you may use this Software only as provided in the license agreement accompanying the software package from which you obtained this Software. If no license agreement applies, then any use, reproduction, modification, translation, or compilation of this Software is prohibited without the express written permission of Infineon.
<br>
Disclaimer: UNLESS OTHERWISE EXPRESSLY AGREED WITH INFINEON, THIS SOFTWARE IS PROVIDED AS-IS, WITH NO WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING, BUT NOT LIMITED TO, ALL WARRANTIES OF NON-INFRINGEMENT OF THIRD-PARTY RIGHTS AND IMPLIED WARRANTIES SUCH AS WARRANTIES OF FITNESS FOR A SPECIFIC USE/PURPOSE OR MERCHANTABILITY. Infineon reserves the right to make changes to the Software without notice. You are responsible for properly designing, programming, and testing the functionality and safety of your intended application of the Software, as well as complying with any legal requirements related to its use. Infineon does not guarantee that the Software will be free from intrusion, data theft or loss, or other breaches (“Security Breaches”), and Infineon shall have no liability arising out of any Security Breaches. Unless otherwise explicitly approved by Infineon, the Software may not be used in any application where a failure of the Product or any consequences of the use thereof can reasonably be expected to result in personal injury.
