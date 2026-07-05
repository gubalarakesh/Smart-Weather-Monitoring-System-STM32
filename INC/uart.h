unsigned char inchar_rx (void );
void outchar_tx(unsigned volatile char c);
void uart6_init(void);
void outstr_tx(char str[]);   //uart 6
void instr_tx(char str[]);
void uart6_config(void);
unsigned char uart6_time_out_inchar_rx (void );