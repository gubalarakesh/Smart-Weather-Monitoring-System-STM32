void KM_ADC_Init(void);
void KM_ADC_Read(void);

/**************************************************************************************************
*          READ_ADC_TEMP() 

* Description : this function describes ,it reads the temp from LM35 sensor and returns the value
* Arguments   : none                                                                         
* Return Type : void                                             
* Notes :  this function describes ,it reads the temp from LM35 sensor and returns the value and print on lcd
****************************************************************************************************/

//It reads the temperature from adc return temp value create global(LM35_temp)  
 int READ_ADC_TEMP();