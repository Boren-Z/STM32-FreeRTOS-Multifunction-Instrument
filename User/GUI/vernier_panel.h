#ifndef __VERNIER_PANEL_H
#define __VERNIER_PANEL_H


void Vernier_Panel_Repaint(void);

void Vernier_Panel_Select(void);

void Vernier_Panel_Deselect(void);

void Vernier_Panel_Adjust(int Direction);


int Get_X1_Vernier(void);
int Get_X2_Vernier(void);
int Get_Y1_Vernier(void);
int Get_Y2_Vernier(void);


#endif
