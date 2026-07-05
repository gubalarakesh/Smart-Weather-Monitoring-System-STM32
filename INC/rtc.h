void Task1_ReadRTC_WriteLCD_1Sec(void);
void Task2_ReadLM35_WriteLCD_5Sec(void);
void Task3_Wi_Fi_Tx(void);
void Task4_Check_InternetStatus(void);
 void Task5_SWMS_Config(void);
 void  RTC_WRITE(void);
 void  RTC_READ(void);
 void I2C_scan(void);
 void SWITCHS_INTERRUPT(void);
 
 /********************rtcconfig************/
 void EEPROMREAD(void);
void seconds_config(void);
void minutes_config(void);
void hours_config(void);
void date_config(void);
void month_config(void);
void year_config(void);
unsigned char dec_to_bcd(unsigned char val);
void update_date(void);