#ifndef __MENU_H__
#define __MENU_H__


extern uint8_t UID[4],Temp[4];

extern uint8_t UI1[4];
extern uint8_t UI2[4];
extern uint8_t UI3[4];
extern uint8_t UI4[4];


uint8_t menu_1();
uint8_t menu_2_Card();
uint8_t menu_2_Finger();
void Card_Add(uint8_t Index,uint8_t *flag);
void Card_Delete(uint8_t Index,uint8_t *flag);
void Card_Clear(uint8_t *flag);
void Finger_Add(uint8_t Index,uint8_t *flag);
void Finger_Delete(uint8_t Index,uint8_t *flag);
void Finger_Clear(uint8_t *flag);

void menu1_1_1();
void menu1_1_2();
void menu1_1_3();
void menu1_2_1();
void menu1_2_2();
void menu1_2_3();

#endif