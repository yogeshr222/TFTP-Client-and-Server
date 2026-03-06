#ifndef TFTP_H
#define TFTP_H

#define B_LIMIT     512
#define PORT        6900

#define OPCODE_RRQ      1
#define OPCODE_WRQ      2
#define OPCODE_DATA     3
#define OPCODE_ACK      4
#define OPCODE_ERROR    5


//client side functions prototype
void connect_server(void);
void put_file(void);
void get_file(void);
void change_mode(void);


#endif
