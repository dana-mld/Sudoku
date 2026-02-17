#include <iostream>
#include <stdio.h>
#include <fstream>
#include <cstring>
#include <stdlib.h>
#include <windows.h>
#include <conio.h>
#include <iomanip>
#include<stdlib.h>
#include <time.h>
#include <unistd.h>
using namespace std;
ofstream fout("date.out");
HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
COORD CursorPosition;
HANDLE hconsole = GetStdHandle(STD_OUTPUT_HANDLE);
const int KEY_ARROW_CHAR1 = 224;
const int KEY_ARROW_UP = 72;
const int KEY_ARROW_DOWN = 80;
const int KEY_ARROW_LEFT = 75;
const int KEY_ARROW_RIGHT = 77;
/**https://soduko-online.com/
https://www.sudokuoftheday.com/free/free-easy-sudoku/
https://theasciicode.com.ar/ **/
void gotoXY(int x, int y);
int grila[9][9], r_1[10], r_2[10], r_3[10], numar_pozitii_nule=0, solutie_valida, copie[9][9],
difficulty, copie2[9][9];
struct
{
int lin, col;
} pozitii[81];
int linie_valida(int lin, int grila[9][9])
{
int i, j;
for(i = 0; i < 8; i++)
for(j = i + 1; j < 9; j++)
if(grila[lin][i] == grila[lin][j] && grila[lin][i] != 0 && grila[lin][j] != 0)
return 0;
return 1;
}
int coloana_valida(int coloana, int grila[9][9])
{
int i, j;
for(i = 0; i < 8; i++)
for(j = i + 1; j < 9; j++)
if(grila[i][coloana] == grila[j][coloana] && grila[i][coloana] != 0 && grila[j][coloana] != 0)
return 0;
return 1;
}
int submatrice_valida(int lin_start, int col_start, int grila[9][9])
{
int valori[9], i, j, ord = 0;
for(i = lin_start; i < lin_start + 3; i++)
for(j = col_start; j < col_start + 3; j++)
if(grila[i][j])
valori[ord++] = grila[i][j];
for(i = 0; i < ord - 1; i++)
for(j = i + 1; j < ord; j++)
if(valori[i] == valori[j] && valori[i] != 0 && valori[j] != 0)
return 0;
return 1;
}
void backtrack(int i_poz, int grila[9][9])
{
int val;
for(val = 1; val <= 9 && !solutie_valida; val++)
{
grila[pozitii[i_poz].lin][pozitii[i_poz].col] = val;
if(linie_valida(pozitii[i_poz].lin, grila) && coloana_valida(pozitii[i_poz].col, grila) &&
submatrice_valida(pozitii[i_poz].lin / 3 * 3, pozitii[i_poz].col / 3 * 3, grila))
if(i_poz + 1 == numar_pozitii_nule)
solutie_valida = 1;
else
backtrack(i_poz + 1, grila);
if(!solutie_valida)
grila[pozitii[i_poz].lin][pozitii[i_poz].col] = 0;
}
}
///START: MATRICE RANDOM
bool neverbeen(int v[], int elem)
{
int c=0;
for(int i=0; i<=8; i++)
if(v[i]==elem)c++;
if(c==0)return 1;
else return 0;
}
void vector_nr(int r_nr[10])
{
for(int i=0; i<=8; i++)
{
int ok=0;
int nr;
while(ok!=1)
{
nr=(rand()%10+1)%10;
if(neverbeen(r_nr, nr)==1)ok=1;
}
if(ok==1)r_nr[i]=nr;
}
}
void compl_submatrici()
{
vector_nr(r_1);
vector_nr(r_2);
vector_nr(r_3);
for(int k=0; k<7; k=k+3)
{
int c=0;
for(int j=k; j<3+k; j++)
{
for(int i=k; i<3+k; i++)
{
if(k==0)grila[i][j]=r_1[c];
if(k==3)grila[i][j]=r_2[c];
if(k==6)grila[i][j]=r_3[c];
c++;
}
}
}
}
void a_random_cell(int &lin, int &col)
{
lin=rand()%9;
col=rand()%9;
}
void afis(int grila[9][9])
{
for(int i=0; i<9; i++)
{
for(int j=0; j<9; j++)fout<<grila[i][j]<<' ';
fout<<endl;
}
}
void final_step()
{
int lin, col, optiune;
for(lin = 0; lin < 9; lin++)
for(col = 0; col < 9; col++)
{
if(grila[lin][col] == 0)
{
pozitii[numar_pozitii_nule].lin = lin;
pozitii[numar_pozitii_nule++].col = col;
}
}
backtrack(0, grila);
///1-easy, 2-mediu, 3-hard
int k;
if(difficulty==1)k=50;
if(difficulty==2)k=55;
if(difficulty==3)k=60;
for(int i=1; i<=k; i++)
{
int lin, col;
a_random_cell(lin, col);
if(lin==5 && col==5)grila[lin][col]=0;
else
{
grila[lin][col]=0;
grila[8-lin][8-col]=0;
}
}
///update pt noi pozitii nule
numar_pozitii_nule=0;
for(lin = 0; lin < 9; lin++)
for(col = 0; col < 9; col++)
{
if(grila[lin][col] == 0)
{
pozitii[numar_pozitii_nule].lin = lin;
pozitii[numar_pozitii_nule++].col = col;
}
}
///copie
for(lin = 0; lin < 9; lin++)
for(col = 0; col < 9; col++)
{
copie[lin][col]=grila[lin][col];
}
for(lin = 0; lin < 9; lin++)
for(col = 0; col < 9; col++)
{
copie2[lin][col]=grila[lin][col];
}
}
///GATA: MATRICE RANDOM
///start: optiuni
void color(int desiredColor)
{
SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), desiredColor);
}
void gotoXY(int x, int y)
{
CursorPosition.X = x;
CursorPosition.Y = y;
SetConsoleCursorPosition(console, CursorPosition);
}
void afis_puzzle();
void play_fill_position(int nr, int c, int l);
void verificare(int grila[9][9], int copie2[9][9])
{
int lin, col;
for(lin = 0; lin < 9; lin++)
for(col = 0; col < 9; col++)
{
if(linie_valida(lin, grila) && coloana_valida(col, grila) && submatrice_valida(lin / 3 * 3, col
/ 3 * 3, grila) )
copie2[lin][col]=grila[lin][col];
else copie2[lin][col]=0;
}
}
void hint(int lin, int col)
{
int ok=0;
int val;
for(val = 1; val <= 9&& ok==0; val++)
{
grila[lin][col]=val;
copie2[lin][col]=val;
if(linie_valida(lin, copie2) && coloana_valida(col, copie2) && submatrice_valida(lin / 3 *
3, col / 3 * 3, copie2))
{ ok=1;
play_fill_position(val, col, lin);
}
}
// solutie_valida=0;backtrack(0, copie2);
// play_fill_position(copie2[lin][col], col, lin);
}
void solutie()
{
afis(copie2);
///update pt noi pozitii nule
numar_pozitii_nule=0;
int lin, col;
for(lin = 0; lin < 9; lin++)
for(col = 0; col < 9; col++)
{
if(grila[lin][col] == 0)
{
pozitii[numar_pozitii_nule].lin = lin;
pozitii[numar_pozitii_nule++].col = col;
}
}
solutie_valida=0; backtrack(0, copie2);
afis(copie2);
for(lin = 0; lin < 9; lin++)
for(col = 0; col < 9; col++)
{
grila[lin][col]=copie2[lin][col] ;
}
afis_puzzle();
}
/*void finish(int grila[9][9], int copie2[9][9])
{
///nr de greseli, ca parametru
cout<<"Felicitari! Ai completat puzzle-ul"<<endl;
///sa aratam in cat timp daca s-ar putea
int scor_max=100;
scor_max=scor_max-n_hint*10-n_undo*10-nr_greseli*10;
cout<<"Scorul tau este: "<<scor_max<<endl;
///event aici: ai avut x greseli, etcc....
}*/
void undo(int l, int c)
{
gotoXY(32+c+3*c, 11+l+l);
cout<<0;
grila[l][c]=0;
}
void entry()
{
///snowflakes
int l=1, c=1;
for(int i=0;i<15;i++)
{
if(i%3==0) { gotoXY(c+i, i+l);
cout<<'*';c=c+4;l=l+3;}
if(i%3==1){ gotoXY(c+i, i+l);
cout<<'*';c=c+12; l=l-6;}
}
gotoXY(24, 14);
for(int i=0;i<6;i++)
cout<<char(178);
for(int i=0;i<3;i++)
{ gotoXY(24, 15+i);
cout<<char(178);
}
gotoXY(24, 18);
for(int i=0;i<6;i++)
cout<<char(178);
for(int i=0;i<3;i++)
{ gotoXY(29, 19+i);
cout<<char(178);
}
gotoXY(24, 22);
for(int i=0;i<6;i++)
cout<<char(178);
//u
for(int i=0;i<9;i++)
{ gotoXY(34, 14+i);
cout<<char(178);
}
gotoXY(34, 22);
for(int i=0;i<6;i++)
cout<<char(178);
for(int i=0;i<9;i++)
{ gotoXY(39, 14+i);
cout<<char(178);
}
for(int i=0;i<9;i++)
{ gotoXY(45, 14+i);
cout<<char(178);
}
gotoXY(46, 14);
for(int i=0;i<5;i++)
cout<<char(178);
gotoXY(51, 15);
cout<<char(178);
gotoXY(52, 16);
cout<<char(178);
gotoXY(53, 17);
cout<<char(178);
gotoXY(53, 18);
cout<<char(178);
gotoXY(53, 19);
cout<<char(178);
gotoXY(52, 20);
cout<<char(178);
gotoXY(51, 21);
cout<<char(178);
gotoXY(50, 22);
cout<<char(178);
gotoXY(46, 22);
for(int i=0;i<5;i++)
cout<<char(178);
for(int i=0;i<7;i++)
{ gotoXY(57, 15+i);
cout<<char(178);
}
gotoXY(58, 14);
for(int i=0;i<5;i++)
cout<<char(178);
gotoXY(58, 22);
for(int i=0;i<5;i++)
cout<<char(178);
for(int i=0;i<7;i++)
{ gotoXY(63, 15+i);
cout<<char(178);
}
for(int i=0;i<9;i++)
{ gotoXY(68, 14+i);
cout<<char(178);
}
for(int i=0;i<5;i++)
{ gotoXY(73-i, 14+i);
cout<<char(178);
}
for(int i=0;i<5;i++)
{ gotoXY(69+i, 18+i);
cout<<char(178);
}
for(int i=0;i<9;i++)
{ gotoXY(79, 14+i);
cout<<char(178);
}
gotoXY(79, 22);
for(int i=0;i<6;i++)
cout<<char(178);
for(int i=0;i<9;i++)
{ gotoXY(85, 14+i);
cout<<char(178);
}
gotoXY(44, 26);
cout<<"Nivel de dificultate";
gotoXY(20, 29);
cout<<"[1] USOR"<<" "<<"[2] MEDIU"<<" "<<"[3] GREU";
char key;
key = _getch();
if(key=='1')difficulty=1;
if(key=='2')difficulty=2;
if(key=='3')difficulty=3;
cout<<endl<<endl;
// system("pause");
system("cls");
}
void play_fill_position(int nr, int c, int l)
{
/**int nr_greseli=0;
grila[l][c]=nr;
gotoXY(32+c+3*c, 11+l+l);
verificare(grila, copie2);
copie2[l][c]=nr;
if(linie_valida(l, copie2) &&coloana_valida(c, copie2) && submatrice_valida(l / 3 * 3, c/ 3 * 3,
copie2))
{color(02);
cout<<nr;
nr_greseli++;
}
else {color(04);
cout<<nr;}
color(7);
**/
grila[l][c]=nr;
copie2[l][c]=nr;
if(linie_valida(l, copie2) &&coloana_valida(c, copie2) && submatrice_valida(l / 3 * 3, c/ 3 * 3,
copie2))
{ copie2[l][c]=grila[l][c];
gotoXY(32+c+3*c, 11+l+l);
color(02);
cout<<nr;
}
else
{
gotoXY(32+c+3*c, 11+l+l);
copie2[l][c]=0;
color(04);
cout<<nr;
}
color(7);
}
void update_poz(int &l, int &c)
{
c++;
if(c==8)l++;
}
void afis_puzzle()
{ int jj=0, a=10;
gotoXY(30, 10);
for(int j=0; j<9; j++)
{
if(j==0)cout << char(201);
else cout<<char(204);
for(int i=0; i<35; i++)
cout << char(205);
if(j==0)cout << char(187);
else cout<<char(185);
a++;gotoXY(30, a);
cout<<char(186);
int c=0;
for(int i=0; i<9; i++)
{
if(i==8) cout<<' '<<grila[j][c]<<' '<<char(186);
else cout<<' '<<grila[j][c]<<' '<<char(124);
c++;
}
a++;gotoXY(30, a);
gotoXY(30, a);
}
// a++;
gotoXY(30, a);
cout << char(200);
for(int i=0; i<35; i++)
cout << char(205);
cout << char(188);
}
void navigation();
void play()
{
afis_puzzle();
navigation();
}
///desene
/*void dundo()
{
cout<<"<--"<<endl;
cout<<" )"<<endl;
cout<<"___"<endl;
}
void dhint()
{
cout<<"( )"<<endl;
}
*/
void navigation()
{
gotoXY(30, 1);
cout<<" ____ _ " ;
gotoXY(30, 2);
cout<<" |"<<" _ "<<char(92)<<" |"<<" | "<<"__ _ _ _ ";
gotoXY(30, 3);
cout<<" | "<<"|_)"<<" | "<<'|'<< char(92)<<" _`"<<" |"<<" |"<<" |"<<'|' ;
gotoXY(30, 4);
cout<<" | __/ "<<"| "<<"| "<<" (_|"<<" | "<<"|_ |"<<"|" ;
gotoXY(30, 5);
cout<<" |_| |_| "<<char(92)<<"__,_ |"<<" "<<char(92)<<"__, |" ;
gotoXY(30, 6);
cout<<" |___/ " <<endl;
int i_am=0, nr_undo=0;
int Set[] = {7,7,7,7,7, 7, 7, 7, 7, 7, 7, 7, 7}; // DEFAULT COLORS
int counter = 7;
char key;
for(int i=0;;)
{
///cifre
gotoXY(80,15);
color(Set[0]);
// cout<<" ___ "<<endl;
cout<<"| 1 |"<<endl;
// cout<<" ___ "<<endl;
gotoXY(80+7,15);
color(Set[1]);
//cout<<" ___ "<<endl;
cout<<"| 2 |"<<endl;
// cout<<" ___ "<<endl;
gotoXY(80+14,15);
color(Set[2]);
// cout<<" ___ "<<endl;
cout<<"| 3 |"<<endl;
// cout<<" ___ "<<endl;
gotoXY(80,17);
color(Set[3]);
//cout<<" ___ "<<endl;
cout<<"| 4 |"<<endl;
// cout<<" ___ "<<endl;
gotoXY(80+7,17);
color(Set[4]);
// cout<<" ___ "<<endl;
cout<<"| 5 |"<<endl;
// cout<<" ___ "<<endl;
gotoXY(80+14,17);
color(Set[5]);
//cout<<" ___ "<<endl;
cout<<"| 6 |"<<endl;
// cout<<" ___ "<<endl;
gotoXY(80, 19);
color(Set[6]);
//cout<<" ___ "<<endl;
cout<<"| 7 |"<<endl;
// cout<<" ___ "<<endl;
gotoXY(80+7,19);
color(Set[7]);
//cout<<" ___ "<<endl;
cout<<"| 8 |"<<endl;
// cout<<" ___ "<<endl;
gotoXY(80+14,19);
color(Set[8]);
//cout<<" ___ "<<endl;
cout<<"| 9 |"<<endl;
// cout<<" ___ "<<endl;
///opt
gotoXY(80,11);
color(Set[9]);
cout<<"Undo";
gotoXY(86,11);
color(Set[10]);
cout<<"Hint";
gotoXY(92,11);
color(Set[11]);
cout<<"Solve";
gotoXY(98,11);
color(Set[12]);
cout<<"Done";
key = _getch();
if(key == 72 && (counter >=2 && counter <= 13))
{
counter--;
}
if(key == 80 && (counter >=1 && counter <= 12))
{
counter++;
}
if(key == '\r')//carriage return
{
if(counter == 1)
{
play_fill_position(1, pozitii[i_am].col, pozitii[i_am].lin);
i_am++;
//update_poz(i_am_c, i_am_l);
}
if(counter == 2)
{
play_fill_position(2, pozitii[i_am].col, pozitii[i_am].lin);
i_am++;
}
if(counter == 3)
{
play_fill_position(3, pozitii[i_am].col, pozitii[i_am].lin);
i_am++;
}
if(counter == 4)
{
play_fill_position(4, pozitii[i_am].col, pozitii[i_am].lin);
i_am++;
}
if(counter == 5)
{
play_fill_position(5, pozitii[i_am].col, pozitii[i_am].lin);
i_am++;
}
if(counter == 6)
{
play_fill_position(6, pozitii[i_am].col, pozitii[i_am].lin);
i_am++;
}
if(counter == 7)
{
play_fill_position(7, pozitii[i_am].col, pozitii[i_am].lin);
i_am++;
}
if(counter == 8)
{
play_fill_position(8, pozitii[i_am].col, pozitii[i_am].lin);
i_am++;
}
if(counter == 9)
{
play_fill_position(9, pozitii[i_am].col, pozitii[i_am].lin);
i_am++;
}
if(counter == 10)
{
i_am--;
nr_undo++;
undo(pozitii[i_am].lin, pozitii[i_am].col);
}
if(counter == 11)
{
hint(pozitii[i_am].lin, pozitii[i_am].col);
i_am++;
}
if(counter == 12)
{
solutie();break;
}
if(counter == 13)
{
break;
}
}
Set[0] = 7;
Set[1] = 7;
Set[2] = 7;
Set[3] = 7;
Set[4] = 7;
Set[5] = 7;
Set[6] = 7;
Set[7] = 7;
Set[8] = 7;
Set[9] = 7;
Set[10] = 7;
Set[11] = 7;
Set[12] = 7;
if(counter == 1)
{
Set[0] = 12;
}
if(counter == 2)
{
Set[1] = 12;
}
if(counter == 3)
{
Set[2] = 12;
}
if(counter == 4)
{
Set[3] = 12;
}
if(counter == 5)
{
Set[4] = 12;
}
if(counter == 6)
{
Set[5] = 12;
}
if(counter == 7)
{
Set[6] = 12;
}
if(counter == 8)
{
Set[7] = 12;
}
if(counter == 9)
{
Set[8] = 12;
}
if(counter == 10)
{
Set[9] = 12;
}
if(counter == 11)
{
Set[10] = 12;
}
if(counter == 12)
{
Set[11] = 12;
}
if(counter == 13)
{
Set[12] = 12;
}
}
}
int main()
{
system("color B0");
entry();
compl_submatrici();
final_step();
int lin, col;
for(lin = 0; lin < 9; lin++)
{for(col = 0; col < 9; col++)
{
fout<<copie2[lin][col]<<' ';
}
fout<<endl;
}
afis_puzzle();
play();
// fout<<minutes<<' '<<seconds;
// navigation();
return 0;
}