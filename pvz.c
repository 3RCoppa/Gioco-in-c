
#include "raylib.h"
struct piante{
int piantax[9];//x delle piante sulla griglia
int piantay[5];//y delle piante sulla griglia
int piantal;// larghezza delle piante
int piantaa;//altezza delle piante
int invetx;//x della pianta sull'inventario
int invety;//y della pianta sull'invetario
float vita;
float danno;
double fr; //fire rate
bool spara[9][9][5];//verifica se è stato sparato il proiettile,1[]  quantità di proiettili, 2[] posizione colonna della pianta, 3[] posizione riga della pianta
};
struct zomb{
int zomby[5];
int zombx;
int zombl;
int zomba;
float vita;
float danno;
int vel;
double fr;
};
int main(){
const int larghezza_schermo=640;
const int altezza_schermo=360;
InitWindow(larghezza_schermo, altezza_schermo, "tvf");
SetTargetFPS(60);
//altro
int area;
//dichiarazioni variabili inventario
int invex[6],invey;//x dell'inventario y dell'inventario
int s;//in quale blocco dell'inventario ti trovi
bool scelto[6];//indica quale slot è stato scelto
//dichiarazione variabili griglia
int colonne[9];
int righe[5];
int sgx;//x della griglia
int sgy;//y della griglia
bool sullagriglia;//indica se si sta o no sulla griglia
int scelto_griglia[9][5];//indica quale blocco della griglia è stato scelto
bool piazzamento[9][5];//indica se un in un blocco del griglia ci sta qualcosa
bool occupato[9][5];
//dichiarazione variabili piante
struct piante pianta[6];
int tipo[9][5];//quale pianta è stata posizionato
int offsetx, offsety;//offset per centrare la pianta nelle celle
//dichiarazione variabili proiettili
int proix[9][9];// x del proiettile
int proiy[5];// y del proiettile
float proir;//raggio del proiettile
double ultisparo;//ultima volta che è stato sparato un colpo
//dichiarazione variabili round
double inizioround;
//inizializazione variabili inventario
area=55;
invey=305;
for(int i=0; i<6; i++){
invex[i]=i*area;
scelto[i]=false;
}
s=0;
//inizializazioni variabili griglia
for(int c=0; c<9; c++){
colonne[c]=c*area;
}
for(int r=0; r<5; r++){
righe[r]=r*area;
}
sgx=0;
sgy=0;
sullagriglia=false;
for(int c=0; c<9; c++){
	for(int r=0; r<5; r++){
	piazzamento[c][r]=false;
	occupato[c][r]=false;
	scelto_griglia[c][r]=0;
	}
}
//inizializzazione variabili piante
offsetx=7;
offsety=6;
for(int i=0; i<6; i++){
pianta[i].invetx=i*area+offsetx;
pianta[i].invety=305+offsety;
pianta[i].piantal=35;
pianta[i].piantaa=40;
}
for(int i=0; i<6; i++){
	for(int c=0; c<9; c++){
	pianta[i].piantax[c]=c*area+offsetx;
	}
	for(int r=0; r<5; r++){
	pianta[i].piantay[r]=r*area+offsety;
	}
}
pianta[1].fr=2;
pianta[1].vita=300;
pianta[1].danno=20;
//inizializazione proietili
proir=10;
for(int i=0; i<5; i++){
	for(int a=0; a<9; a++) pianta[1].spara[a][a][i]=false;
}
ultisparo=0;

for(int c=0; c<9; c++){
	for(int a=0; a<9; a++){
		proix[c][a]=c*area+15;
		}
}
for(int i=0; i<5; i++) proiy[i]=i*area;
int z=0;
//inizializazione variabili zombi
struct zomb zombi[5];
for(int r=0; r<5; r++){
	zombi[0].zomby[r]=r*area;
}
zombi[0].zombx=9*area;
zombi[0].zombl=25;
zombi[0].zomba=50;
zombi[0].vita=200;
zombi[0].danno=75;
zombi[0].vel=100;
zombi[0].fr=1;
double ultimorso=0;
int zombpos[10];
bool zombnato[10];
for(int i; i<10; i++){
zombnato[i]=false;
}
//inizializazione variabili round
inizioround=10;
while(!WindowShouldClose()){
float dt=GetFrameTime();
double timer=GetTime();
//movimento sull'inventario
if(!sullagriglia){
	if(IsKeyPressed(KEY_A)){
		if(s!=0){
		s--;
		}
	}
	if(IsKeyPressed(KEY_D)){
        	if(s!=5){
        	s++;
        	}
	}
	//scelta di una pianta
	if(IsKeyPressed(KEY_W)){
	scelto[s]=true;
	sullagriglia=true;
	}
}
//movimento sulla griglia
if(sullagriglia){
	if(IsKeyPressed(KEY_A)){
                if(sgx!=0){
                sgx--;
                }
        }
        if(IsKeyPressed(KEY_D)){
                if(sgx!=8){
                sgx++;
                }
        }if(IsKeyPressed(KEY_W)){
                if(sgy!=0){
                sgy--;
                }
        }
        if(IsKeyPressed(KEY_S)){
                if(sgy!=5){
                sgy++;
                }
        }//posiziona la pianta scelta
	if(IsKeyPressed(KEY_SPACE)){
	for(int i=0; i<6; i++) scelto[i]=false;
	if(scelto_griglia[sgx][sgy]==0){
		sullagriglia=false;
		piazzamento[sgx][sgy]=true;
		tipo[sgx][sgy]=s;
		scelto_griglia[sgx][sgy]=1;
		}
	}
}
//piante che si attivano
for(int c=0; c<9; c++){
        for(int r=0; r<5; r++){
                if(piazzamento[c][r]){
                        if(tipo[c][r]==0);
                        if(tipo[c][r]==1){
				if(timer-ultisparo>=pianta[1].fr){
					ultisparo=timer;
					pianta[1].spara[z][c][r]=true;
					z++;
					if(z>=9)z=0;
				}
			}
                        if(tipo[c][r]==2);
                        if(tipo[c][r]==3);
                        if(tipo[c][r]==4);
                        if(tipo[c][r]==5);
                }
        }
}
if(timer>=inizioround){

}
BeginDrawing();
ClearBackground(RAYWHITE);
//disegno inventario
for(int i=0; i<6; i++){
DrawRectangle(invex[i], invey, area-3, area, BLACK);
}
//disegno slot inventario selezionato
if(!sullagriglia){
DrawRectangleLines(invex[s], invey, area-3, area, YELLOW);
}
//disegno pianta sull'inventario
DrawRectangle(pianta[0].invetx,pianta[0].invety, pianta[0].piantal,pianta[0].piantaa,BLUE);
DrawRectangle(pianta[1].invetx,pianta[1].invety, pianta[1].piantal,pianta[1].piantaa,PINK);
DrawRectangle(pianta[2].invetx,pianta[2].invety, pianta[2].piantal,pianta[2].piantaa,ORANGE);
DrawRectangle(pianta[3].invetx,pianta[3].invety, pianta[3].piantal,pianta[3].piantaa,MAROON);
DrawRectangle(pianta[4].invetx,pianta[4].invety, pianta[4].piantal,pianta[4].piantaa,VIOLET);
DrawRectangle(pianta[5].invetx,pianta[5].invety, pianta[5].piantal,pianta[5].piantaa,RED);
//disegno griglia
for(int c=0; c<9; c++){
	for(int r=0; r<5; r++){
	DrawRectangleLines(colonne[c], righe[r], area, area, BLUE);
	}
}
if(sullagriglia){
DrawRectangle(colonne[sgx], righe[sgy], area, area, PURPLE);
}
//disegno pianta sulla griglia
for(int c=0; c<9; c++){
        for(int r=0; r<5; r++){
        	if(piazzamento[c][r]){
			if(tipo[c][r]==0)DrawRectangle(pianta[0].piantax[c], pianta[0].piantay[r], pianta[0].piantal, pianta[0].piantaa,BLUE);
			if(tipo[c][r]==1){
			DrawRectangle(pianta[1].piantax[c], pianta[1].piantay[r], pianta[1].piantal, pianta[1].piantaa,PINK);
						for(int k=0; k<9; k++){
							if(pianta[1].spara[k][c][r]){
							if(proix[c][k]<=640){
							DrawCircle(proix[c][k], proiy[r], proir, GREEN);
							proix[c][k]+=200*dt;
							}
							if(proix[c][k]>=840){
							pianta[1].spara[k][c][r]=false;
							proix[c][k]=pianta[1].piantax[c];
						}
					}
				}
			}
			if(tipo[c][r]==2)DrawRectangle(pianta[2].piantax[c], pianta[2].piantay[r], pianta[2].piantal, pianta[2].piantaa,ORANGE);
                        if(tipo[c][r]==3)DrawRectangle(pianta[3].piantax[c], pianta[3].piantay[r], pianta[3].piantal, pianta[3].piantaa,MAROON);
			if(tipo[c][r]==4)DrawRectangle(pianta[4].piantax[c], pianta[4].piantay[r], pianta[4].piantal, pianta[4].piantaa,VIOLET);
                        if(tipo[c][r]==5)DrawRectangle(pianta[5].piantax[c], pianta[5].piantay[r], pianta[5].piantal, pianta[5].piantaa,RED);
		}
        }
}
/*
if(timer>=inizioround){
	for(int i=0; i<10; i++){
		if(!zombnato[i])zombpos[i]=GetRandomValue(0,4);
		zombnato[i]=true;
	}
	DrawRectangle(zombi[0].zombx, zombi[0].zomby[zombpos[i]], zombi[0].zombl, zombi[0].zomba, RED);
}*/
//DrawText(TextFormat("Timer %.4f", timer), 40, 60, 25, BLACK);
//DrawText(TextFormat("sparo %.4f", ultisparo), 40, 120, 25, BLACK);

EndDrawing();
}
CloseWindow();

return 0;
}
