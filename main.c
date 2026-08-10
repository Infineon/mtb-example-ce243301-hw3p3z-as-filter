/*******************************************************************************
* File Name:   main.c
*
* Description: This is the source code for example that demonstrate HW 3P3Z filter 
*              working as a low pass filter implemented using using PDL APIs 
*              for ModusToolbox.
*
* Related Document: See README.md
*
*
*******************************************************************************
* (c) 2024-2026, Infineon Technologies AG, or an affiliate of Infineon
* Technologies AG. All rights reserved.
* This software, associated documentation and materials ("Software") is
* owned by Infineon Technologies AG or one of its affiliates ("Infineon")
* and is protected by and subject to worldwide patent protection, worldwide
* copyright laws, and international treaty provisions. Therefore, you may use
* this Software only as provided in the license agreement accompanying the
* software package from which you obtained this Software. If no license
* agreement applies, then any use, reproduction, modification, translation, or
* compilation of this Software is prohibited without the express written
* permission of Infineon.
*
* Disclaimer: UNLESS OTHERWISE EXPRESSLY AGREED WITH INFINEON, THIS SOFTWARE
* IS PROVIDED AS-IS, WITH NO WARRANTY OF ANY KIND, EXPRESS OR IMPLIED,
* INCLUDING, BUT NOT LIMITED TO, ALL WARRANTIES OF NON-INFRINGEMENT OF
* THIRD-PARTY RIGHTS AND IMPLIED WARRANTIES SUCH AS WARRANTIES OF FITNESS FOR A
* SPECIFIC USE/PURPOSE OR MERCHANTABILITY.
* Infineon reserves the right to make changes to the Software without notice.
* You are responsible for properly designing, programming, and testing the
* functionality and safety of your intended application of the Software, as
* well as complying with any legal requirements related to its use. Infineon
* does not guarantee that the Software will be free from intrusion, data theft
* or loss, or other breaches ("Security Breaches"), and Infineon shall have
* no liability arising out of any Security Breaches. Unless otherwise
* explicitly approved by Infineon, the Software may not be used in any
* application where a failure of the Product or any consequences of the use
* thereof can reasonably be expected to result in personal injury.
*******************************************************************************/


/*******************************************************************************
* Header Files
*******************************************************************************/
#include "cy_pdl.h"
#include "cybsp.h"
#include "cy_retarget_io.h"
#include "mtb_hal.h"

/*******************************************************************************
* Macros
*******************************************************************************/
/* Macros for frequency update */
#define SINE_INTR_PERIOD_MIN 100
#define POT_INTR_PERIOD_SCALE 5
#define MIN_PERIOD_POT_COUNT  10

#define GET_SINE_FREQ(period) (SINE_INTR_PWM_CLOCK_FREQ/((SINE_COUNTER_MAX+1)*period))
#define SINE_COUNTER_MAX 99

/* Interrupt priority for TXDMA */
#define TXDMA_INTERRUPT_PRIORITY (7u)
/*******************************************************************************
* Global Variables
*******************************************************************************/
uint32_t filter_data = 0;
uint32_t pot_data    = 0;
uint32_t period      = SINE_INTR_PERIOD_MIN;
uint32_t counter     = 0;

/* Look up table for sine wave generation */
uint32_t sinewave_pattern[] = {2062,2198,2300,2434,2565,2662,2788,2880,2998,3112,
           3193,3296,3369,3461,3545,3603,3674,3721,3777,3824,
           3853,3883,3900,3915,3920,3917,3905,3890,3861,3824,
           3789,3736,3690,3622,3545,3483,3393,3321,3219,3112,
           3027,2910,2819,2694,2565,2467,2333,2232,2096,1960,
           1857,1721,1619,1485,1354,1257,1131,1039,921,807,
           726,623,550,458,374,316,245,198,142,95,
           66,36,19,4,0,2,14,29,58,95,
           130,183,229,297,374,436,526,598,700,807,
           892,1009,1100,1225,1354,1452,1586,1687,1823,1959};

/* Configure interrupt for generating sine wave */
cy_stc_sysint_t sine_pwm_intr_config =
{
    .intrSrc = SINE_INTR_PWM_IRQ,
    .intrPriority = 1U,
};

/* For the Retarget -IO (Debug UART) usage */
static cy_stc_scb_uart_context_t    DEBUG_UART_context;           /** UART context */
static mtb_hal_uart_t               DEBUG_UART_hal_obj;           /** Debug UART HAL object  */
/*******************************************************************************
* Function Prototypes
*******************************************************************************/
void sine_pwm_isr();

void tx_dma_complete(void);
void configure_tx_dma(void);
/*******************************************************************************
* Function Definitions
*******************************************************************************/

/*******************************************************************************
* Function Name: main
********************************************************************************
* Summary:
* This is the main function. It sets up a BSP, TCPWM, HW 3P3Z filter, ADC, DAC 
* and UART. The main while loop reads the instantaneous sinewave frequency and 
* prints it through the debug UART terminal.
*
* Parameters:
*  void
*
* Return:
*  int
*
*******************************************************************************/
int main(void)
{
    cy_rslt_t result;

#if defined (CY_DEVICE_SECURE)
    cyhal_wdt_t wdt_obj;

    /* Clear watchdog timer so that it doesn't trigger a reset */
    result = cyhal_wdt_init(&wdt_obj, cyhal_wdt_get_max_timeout_ms());
    CY_ASSERT(CY_RSLT_SUCCESS == result);
    cyhal_wdt_free(&wdt_obj);
#endif

    /* Initialize the device and board peripherals */
    result = cybsp_init();

    /* Board init failed. Stop program execution */
    if (result != CY_RSLT_SUCCESS)
    {
        CY_ASSERT(0);
    }

    /* Enable global interrupts */
    __enable_irq();

    /* Debug UART init */
    result = (cy_rslt_t)Cy_SCB_UART_Init(DEBUG_UART_HW, &DEBUG_UART_config, &DEBUG_UART_context);

    /* UART init failed. Stop program execution */
    if (result != CY_RSLT_SUCCESS)
    {
        CY_ASSERT(0);
    }

    Cy_SCB_UART_Enable(DEBUG_UART_HW);

    /* Setup the HAL UART */
    result = mtb_hal_uart_setup(&DEBUG_UART_hal_obj, &DEBUG_UART_hal_config, &DEBUG_UART_context, NULL);

    /* HAL UART init failed. Stop program execution */
    if (result != CY_RSLT_SUCCESS)
    {
        CY_ASSERT(0);
    }

    result = cy_retarget_io_init(&DEBUG_UART_hal_obj);

    /* HAL retarget_io init failed. Stop program execution */
    if (result != CY_RSLT_SUCCESS)
    {
        CY_ASSERT(0);
    }

    /*start HPPASS*/
    HPPASS_start();

    /* HW 3P3Z Filter init */
    Cy_HPPASS_HWFILT3P3Z_TOP_PeripheralEnable();
    Cy_HPPASS_HWFILT3P3Z_InitFilterConfig(LPF_HW, &LPF_Set_0_config);
    Cy_HPPASS_HWFILT3P3Z_Write_DATA_IN0(LPF_HW, 0);
    Cy_HPPASS_HWFILT3P3Z_FilterEnable(LPF_HW, true);    

    /*Sine wave PWM init*/
    Cy_TCPWM_PWM_Init(SINE_INTR_PWM_HW, SINE_INTR_PWM_NUM, &SINE_INTR_PWM_config);
    Cy_TCPWM_PWM_Enable(SINE_INTR_PWM_HW, SINE_INTR_PWM_NUM);

    /* Register ISR and enable interupt for sine wave generation. */
    Cy_SysInt_Init(&sine_pwm_intr_config, &sine_pwm_isr);
    NVIC_EnableIRQ(sine_pwm_intr_config.intrSrc);

    Cy_TCPWM_TriggerStart_Single(SINE_INTR_PWM_HW, SINE_INTR_PWM_NUM);

    configure_tx_dma();    

    /*Filter PWM init*/
    Cy_TCPWM_PWM_Init(FILT_TRIG_PWM_HW, FILT_TRIG_PWM_NUM, &FILT_TRIG_PWM_config);
    Cy_TCPWM_PWM_Enable(FILT_TRIG_PWM_HW, FILT_TRIG_PWM_NUM);
    Cy_TCPWM_TriggerStart_Single(FILT_TRIG_PWM_HW, FILT_TRIG_PWM_NUM);

    /* \x1b[2J\x1b[;H - ANSI ESC sequence for clear screen */
    printf("\x1b[2J\x1b[;H");
    printf("************************************************************\r\n");
    printf("PSOC Control C3: HW3P3Z as a low pass filter\r\n");
    printf("************************************************************\r\n\n");
    printf("Connect the DAC 0 output to ADC Sampler 1 using a wire. \r\n");
    printf("Rotate the potentiometer to change the source frequency. \r\n");
    printf("Observe the filtered output on DAC 1 output.\r\n\n");
    
    for (;;)
    {
        printf("Frequency %4d\r", (int)GET_SINE_FREQ(period));
    }
}


/*******************************************************************************
* Function Name: pwm_compare_isr
*********************************************************************************
* Summary:
* This is the interrupt service routine for the generation of the sine wave.
* Modulation of the sine wave frequency using the pot is also done inside this ISR.
*
* Parameters:
*  void
*
* Return:
*  void
*
*******************************************************************************/
void sine_pwm_isr()
{
    /* Clear interrupt. */
    Cy_TCPWM_ClearInterrupt(SINE_INTR_PWM_HW, SINE_INTR_PWM_NUM, CY_TCPWM_INT_ON_CC0_OR_TC);

    /* Writing the lookup table entries to the DAC input to generate sine wave. */
    Cy_HPPASS_DAC_WriteValue(0, (uint16_t)sinewave_pattern[counter]);

    /* counter for indexing the sine wave look up table. */
    if(counter < SINE_COUNTER_MAX)
    {
        counter+=1;
    }
    else
    {
        counter = 0;
    }

    /* read the potentiometer data */
    pot_data = Cy_HPPASS_SAR_Result_ChannelRead(ADC_POT_CHAN_IDX);

    /* Calculate the period for changing the frequency based
     * on the potentiometer state*/
    if(pot_data > MIN_PERIOD_POT_COUNT)
    {
        period = pot_data * POT_INTR_PERIOD_SCALE;
    }
    else
    {
        period = SINE_INTR_PERIOD_MIN;
    }

    /* Update the frequency of the sinewave based on the period. */
    Cy_TCPWM_PWM_SetPeriod0(SINE_INTR_PWM_HW, SINE_INTR_PWM_NUM, period);

    /* Trigger SAR ADC group 0 conversion */
    Cy_HPPASS_SetFwTrigger(CY_HPPASS_TRIG_0_MSK);
}

/******************************************************************************
* Function Name: configure_tx_dma
*******************************************************************************
*
* Summary:      This function configure the transmit DMA block 
*
* Parameters:   tx_buffer
*
* Return:       (uint32_t) INIT_SUCCESS or INIT_FAILURE
*
******************************************************************************/
void configure_tx_dma()
{
     cy_en_dma_status_t dma_init_status;
     const cy_stc_sysint_t intTxDma_cfg =
     {
         .intrSrc      = FILTER_DMA_IRQ,
         .intrPriority = TXDMA_INTERRUPT_PRIORITY
     };
     /* Initialize descriptor */
     dma_init_status = Cy_DMA_Descriptor_Init(&FILTER_DMA_Descriptor_0, &FILTER_DMA_Descriptor_0_config);
     if (dma_init_status!=CY_DMA_SUCCESS)
     {
         CY_ASSERT(0);
     }

     dma_init_status = Cy_DMA_Channel_Init(FILTER_DMA_HW, FILTER_DMA_CHANNEL, &FILTER_DMA_channelConfig);
     if (dma_init_status!=CY_DMA_SUCCESS)
     {
         CY_ASSERT(0);
     }

     /* Set source and destination for descriptor 1 */
     Cy_DMA_Descriptor_SetSrcAddress(&FILTER_DMA_Descriptor_0, (void*)&HPPASS_HWFILT3P3Z_DATA_OUT(HPPASS_BASE, 0));
     Cy_DMA_Descriptor_SetDstAddress(&FILTER_DMA_Descriptor_0, (void*)&HPPASS_DAC_VAL(HPPASS_BASE, 1));

     /* Initialize and enable the interrupt from TxDma */
     Cy_SysInt_Init(&intTxDma_cfg,&tx_dma_complete);
     NVIC_EnableIRQ((IRQn_Type)intTxDma_cfg.intrSrc);

      /* Enable DMA interrupt source. */
     Cy_DMA_Channel_SetInterruptMask(FILTER_DMA_HW, FILTER_DMA_CHANNEL, CY_DMA_INTR_MASK);
     /* Enable DMA block to start descriptor execution process */

     Cy_DMA_Channel_Enable(FILTER_DMA_HW, FILTER_DMA_CHANNEL);
     Cy_DMA_Enable(FILTER_DMA_HW);

}

/******************************************************************************
* Function Name: tx_dma_complete
*******************************************************************************
*
* Summary:      This function check the tx DMA status
*
* Parameters:   None
*
* Return:       None
*
******************************************************************************/
void tx_dma_complete(void)
{
     /* Check tx DMA status */
     if ((CY_DMA_INTR_CAUSE_COMPLETION    != Cy_DMA_Channel_GetStatus(FILTER_DMA_HW, FILTER_DMA_CHANNEL)) &&
         (CY_DMA_INTR_CAUSE_CURR_PTR_NULL != Cy_DMA_Channel_GetStatus(FILTER_DMA_HW, FILTER_DMA_CHANNEL)))
     {
         /* DMA error occurred while TX operations */
         CY_ASSERT(0);
     }

     /* Clear tx DMA interrupt */
     Cy_DMA_Channel_ClearInterrupt(FILTER_DMA_HW, FILTER_DMA_CHANNEL);
}

/* [] END OF FILE */
