#include <iostream>
#include <string>
#include <windows.h>
#include <random>
#include <conio.h> 

using namespace std;

void gotoxy(int x, int y) {
    HANDLE hcon = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD dwPos;
    dwPos.X = x;
    dwPos.Y = y;
    SetConsoleCursorPosition(hcon, dwPos);
}

void setColor(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

void ocultarCursor() {
    HANDLE hcon = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cci;
    cci.dwSize = 2;
    cci.bVisible = FALSE;
    SetConsoleCursorInfo(hcon, &cci);
}

enum Estado {
    NORMAL,
    COMIENDO,
    TRISTE,
    BANANDO,
    JUGAR,
    DORMIR
};

class mascota {
public:
    string nombre;
    int edad;
    int hambre;
    int felicidad;
    double temperatura;
    bool suciedad;
    int energia;

    mascota(string nombre, int edad) {
        this->nombre = nombre;
        this->edad = edad;
        this->hambre = 100;
        this->felicidad = 100;
        this->temperatura = random_device{}() % 21 + 20;
        this->suciedad = false;
        this ->energia = 100;
    }

    void set_estado_suciedad() {
        suciedad = true;
    }

    void comer() {
        hambre += 10;
        energia += 15;
        felicidad += 15;
        if (hambre > 100) hambre = 100;
        if (energia > 100) energia = 100;
        if (felicidad > 100) felicidad = 100;
    }

    void jugar() {
        hambre -= 10;
        energia -= 10;
        felicidad += 20;
        if (hambre < 0) hambre = 0;
        if (energia < 0) energia = 0;
        if (felicidad > 100) felicidad = 100;
    }

    void banar() {
        suciedad = false;
        energia -= 5;
        felicidad += 5;
        if (energia < 0) energia = 0;
        if (felicidad > 100) felicidad = 100;
    }

    void activar_calefaccion() {
        temperatura += 10;
        felicidad += 5;
        if (temperatura > 40) temperatura = 40;
        if (felicidad > 100) felicidad = 100;
    }
    void dormir() {
        energia += 50;
        felicidad += 10;
        if (energia > 100) energia = 100;
        if (felicidad > 100) felicidad = 100;
    }
};

void dibujarInterfaz(mascota& miMascota, Estado estado) {
    system("cls");
    string cara;

setColor(112); 
for (int i = 1; i <= 6; i++) {
    gotoxy(3, i);
    cout << "            ";
}
// pixelart
setColor(96); // contorno
gotoxy(5,3); cout << " ██  ██ ";
gotoxy(5,4); cout << "████████"; setColor(112); 
gotoxy(5,5); cout << "████████";
                    //carita
setColor(0); 
switch (estado) {
    case NORMAL:
        gotoxy(6,5); cout << "^ - ^ ";
        break;
    case COMIENDO:
        gotoxy(6,5); cout << "^ o ^ ";
        break;
    case TRISTE:
        gotoxy(6,5); cout << "T _ T ";
        break;
    case DORMIR:
        gotoxy(6,5); cout << "— _ — ";
        break;
    case JUGAR:
        gotoxy(6,5); cout << "◕ v ◕ ";
        break;
    case BANANDO:
        gotoxy(6,5); cout << "^ - ^; ";
        break;
}

    gotoxy(35, 2); cout << "--- ESTADO DE " << miMascota.nombre << " ---"; 
    gotoxy(35, 3); cout << "Hambre:      " << miMascota.hambre << " / 100   "; 
    gotoxy(35, 4); cout << "Temperatura: " << miMascota.temperatura << "C / 40 C  ";
    gotoxy(35, 5); cout << "Suciedad:    " << (miMascota.suciedad ? "Sucio  " : "Limpio ");
    gotoxy(35, 6); cout << "Edad:        " << miMascota.edad << " años   ";
    gotoxy(35, 7); cout << "Energia:     " << miMascota.energia << " / 100   ";
    gotoxy(35, 8); cout << "Felicidad:   " << miMascota.felicidad << " / 100   ";
    // CONTROLES
    gotoxy(2, 10); cout << "1: Comer  2: Jugar  3: Banar  4: Calefaccion   5: Dormir   0: Salir";
}

int main() {
    string nombre, genero;
    int edad, contadorSegundos = 0;
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    ocultarCursor();

    cout << "Nombre: ";
    getline(cin, nombre);
    cout << "Edad: ";
    cin >> edad;
    cin.ignore(); // Limpiar el buffer de entrada

    mascota mascota(nombre, edad);
    Estado estado = NORMAL;

    while (true) {
        // CAMBIO AUTOMÁTICO A TRISTE
        if (mascota.temperatura < 15 || mascota.suciedad || mascota.hambre < 20
            || mascota.energia < 20 || mascota.felicidad < 30) {
            estado = TRISTE;
        } else if (estado != COMIENDO && estado != BANANDO && estado != JUGAR && estado != DORMIR && estado != TRISTE) {
            estado = NORMAL;
        }

        dibujarInterfaz(mascota, estado);

        // INPUT SIN BLOQUEAR
        if (kbhit()) {
            char tecla = getch();

            switch (tecla) {
                case '1':
                    mascota.comer();
                    estado = COMIENDO;
                    break;
                case '2':
                    mascota.jugar();
                    estado = JUGAR;
                    break;
                case '3':
                    mascota.banar();
                    estado = BANANDO;
                    break;
                case '4':
                    mascota.activar_calefaccion();
                    estado = NORMAL;
                    break;
                case '5':
                    mascota.dormir();
                    estado = DORMIR;
                    break;
                case '0':
                    return 0;
            }
        }
        Sleep(1000);
        contadorSegundos++;
        if (contadorSegundos % 5 == 0) {
            mascota.hambre -= 2;
            if (mascota.hambre < 0) mascota.hambre = 0;
            mascota.temperatura -= 0.5;
            if (mascota.temperatura < 0) mascota.temperatura = 0;
        }
        if (contadorSegundos % 20 == 0) {
            if (random_device{}() % 2 == 1) {
                mascota.set_estado_suciedad();
            }
        }
        if (contadorSegundos % 100 == 0) {
            mascota.edad++;
        }
    }
return 0;
}