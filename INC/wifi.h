int wifi_init(void);
void wifi_operation(void);
int WiFi_ok_response(void);
int IS_WIFI_FOUND(void);

void RESET_WIFI(void);


int WIFI_JAPQ_RESPONSE(void);
//int IS_WIFI_CONNECTED(void);
int IS_WIFI_CONNECTED(void);

int WIFI_CWJAP_RESPONSE(void);



int WIFI_STATUS_RESPONSE(void);

//function return 0 if data send to server otherwise return 1(if data not sent)
int WIFI_OPEARION(void);

//this function return the len of string
int my_str_len(char str[]);	

#define       WIFIFOUND          0
#define       WIFINOTFOUND       1


#define  		 CONNECTED           0
#define 		 NOTCONNECTED        1

//#define       MODERESPONSE     0

#define     WIFICONNECTED     0
#define     CONNECTIONFAIL    1
#define     WRONGPASSWORD     2

#define       CIPFAIL         5
#define       GOTIP           2


#define       STATUSCONNECTED       3
#define       DISCONNECTED          4
#define       DATASEND              0
#define      	DATANOTSEND           1 

