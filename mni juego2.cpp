/*
 * Juego: Vanguardia Estelar: Horizonte Zero
 * Modelo: Modelo B - Cazadores del espacio (juego de naves)
 * Integrantes: Sebastian Hernandez - Rafael Cabello
 * Asignatura: Lenguaje de Programacion II (C++) - Seccion A (2026-II)
 */

#include <iostream>
#include <iomanip>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <limits>
#include <windows.h>
#include <conio.h>

using namespace std;

// Constantes globales permitidas (dimensiones de consola 80x25 y limites)
const int ANCHO_CONS = 80;
const int ALTO_CONS = 25;
const int LIM_IZQ = 2;
const int LIM_DER = 77;
const int FILA_HUD = 1;
const int FILA_JUGADOR = 21;
const int FILA_SUELO = 23;
const int MAX_ENEMIGOS = 24;
const int MAX_DIS_JUG = 12;
const int MAX_DIS_ENE = 18;
const int MAX_ASTEROIDES = 12;
const int VIDA_JEFE_CAMPANA = 30;
const int VIDA_JEFE_DUELO = 20;
const int COOLDOWN_ESPECIAL_DUELO = 8;

/*
 * Funcion: gotoxy
 * Que hace: Ubica el cursor de la consola en la columna x y fila y.
 * Que recibe: int x (columna), int y (fila).
 * Que retorna: Nada (void).
 */
void gotoxy(int x, int y) {
    COORD pos;
    pos.X = static_cast<SHORT>(x);
    pos.Y = static_cast<SHORT>(y);
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
}

/*
 * Funcion: color
 * Que hace: Cambia el color del texto en la consola usando atributos de Windows.
 * Que recibe: int c (codigo de color).
 * Que retorna: Nada (void).
 */
void color(int c) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), static_cast<WORD>(c));
}

/*
 * Funcion: limpiarLinea
 * Que hace: Borra una franja horizontal de caracteres escribiendo espacios.
 * Que recibe: int xInicio, int xFin, int fila.
 * Que retorna: Nada (void).
 */
void limpiarLinea(int xInicio, int xFin, int fila) {
    color(7);
    for (int x = xInicio; x <= xFin; x++) {
        gotoxy(x, fila);
        cout << ' ';
    }
}

/*
 * Funcion: dibujarMarcoEscena
 * Que hace: Dibuja una franja divisoria inferior y un encabezado limpio en pantalla.
 * Que recibe: Nada (void).
 * Que retorna: Nada (void).
 */
void dibujarMarcoEscena() {
    color(8);
    gotoxy(1, 2);
    for (int x = 1; x <= 79; x++) {
        cout << '=';
    }
    gotoxy(1, FILA_SUELO);
    for (int x = 1; x <= 79; x++) {
        cout << '-';
    }
    color(7);
}

/*
 * Funcion: leerOpcionMenu
 * Que hace: Lee y valida una opcion entera dentro del rango [minVal, maxVal].
 * Que recibe: int minVal (limite inferior), int maxVal (limite superior).
 * Que retorna: int con la opcion valida elegida por el usuario.
 */
int leerOpcionMenu(int minVal, int maxVal) {
    int opcion = 0;
    bool valida = false;

    do {
        if (!(cin >> opcion)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            color(12);
            gotoxy(10, 19);
            cout << "Entrada invalida: escriba solo un numero entero (" << minVal << "-" << maxVal << ").   ";
        } else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            if (opcion < minVal || opcion > maxVal) {
                color(12);
                gotoxy(10, 19);
                cout << "Opcion fuera de rango: elija un numero entre " << minVal << " y " << maxVal << ".        ";
            } else {
                valida = true;
            }
        }

        if (!valida) {
            color(7);
            gotoxy(37, 17);
            cout << "      ";
            gotoxy(37, 17);
        }
    } while (!valida);

    return opcion;
}

/*
 * Funcion: dibujarMenuPrincipal
 * Que hace: Dibuja el menu principal con diseno original, estrellas y puntaje maximo de sesion.
 * Que recibe: int recordSesion (mayor puntaje logrado en la sesion actual).
 * Que retorna: Nada (void).
 */
void dibujarMenuPrincipal(int recordSesion) {
    system("cls");

    int estX[12] = {4, 15, 28, 46, 60, 74, 9, 53, 69, 21, 38, 66};
    int estY[12] = {2, 5, 2, 3, 2, 6, 9, 7, 11, 13, 6, 15};
    for (int i = 0; i < 12; i++) {
        color(i % 2 == 0 ? 8 : 15);
        gotoxy(estX[i], estY[i]);
        cout << (i % 3 == 0 ? '+' : '*');
    }

    color(11);
    gotoxy(16, 2);
    cout << "+-------------------------------------------+";
    gotoxy(16, 3);
    cout << "|   V A N G U A R D I A   E S T E L A R     |";
    color(14);
    gotoxy(16, 4);
    cout << "|     [ HORIZONTE ZERO - MODELO B ]         |";
    color(11);
    gotoxy(16, 5);
    cout << "+-------------------------------------------+";

    color(15);
    gotoxy(24, 7);
    cout << "Record de la sesion: ";
    color(10);
    cout << recordSesion << " pts";

    color(15);
    gotoxy(19, 9);
    cout << "1. Campana - 10 niveles";
    gotoxy(19, 11);
    cout << "2. Duelo: Nave vs. Jefe (2 jugadores)";
    gotoxy(19, 13);
    cout << "3. Instrucciones y controles";
    gotoxy(19, 15);
    cout << "4. Salir";

    color(14);
    gotoxy(19, 17);
    cout << "Elija una opcion: ";

    // Diseno original de nave del jugador en el menu
    color(10);
    gotoxy(37, 21);
    cout << " _^_ ";
    color(11);
    gotoxy(37, 22);
    cout << "/[O]\\";
    color(14);
    gotoxy(37, 23);
    cout << "d/ \\b";

    color(7);
    gotoxy(37, 17);
}

/*
 * Funcion: mostrarInstrucciones
 * Que hace: Muestra las reglas de ambos modos, controles y el funcionamiento del ataque especial.
 * Que recibe: Nada (void).
 * Que retorna: Nada (void).
 */
void mostrarInstrucciones() {
    system("cls");
    color(11);
    gotoxy(20, 1);
    cout << "=== INSTRUCCIONES Y CONTROLES ===";

    color(14);
    gotoxy(3, 3);
    cout << "MODO 1 - CAMPANA (10 NIVELES):";
    color(7);
    gotoxy(3, 4);
    cout << "- Mover nave: A / D o Flechas Izq / Der (desplazamiento fluido). W / Espacio: tiro.";
    gotoxy(3, 5);
    cout << "- 2 tipos de enemigos (1 y 2 impactos), mas formaciones y velocidad progresiva.";
    gotoxy(3, 6);
    cout << "- Niveles 7-9: formaciones rapidas con enemigos que se lanzan en picada.";
    gotoxy(3, 7);
    cout << "- Nivel 10: Jefe Final con 2 escoltas, rafagas de 3 tiros y Rayo Barredor";
    gotoxy(3, 8);
    cout << "  (parpadea 2 s de aviso, dura 1.5 s; bajo 50% de vida se mueve cada 6 s).";

    color(14);
    gotoxy(3, 10);
    cout << "MODO 2 - DUELO (2 JUGADORES):";
    color(7);
    gotoxy(3, 11);
    cout << "- Mapas: 1) Espacio Abierto  2) Cinturon de Asteroides (se rompen en 3 tiros).";
    gotoxy(3, 12);
    cout << "- Jugador 1 (Nave, 3 vidas): A/D mover, W disparar.";
    gotoxy(3, 13);
    cout << "- Jugador 2 (Jefe, 20 impactos): Flechas Izq/Der mover, Arriba tiro, Abajo especial (8 s).";

    color(13);
    gotoxy(3, 15);
    cout << "REGLAS GENERALES:";
    color(7);
    gotoxy(3, 16);
    cout << "- Pulsa ESC en cualquier momento para volver al menu principal.";
    gotoxy(3, 17);
    cout << "- Pierdes 1 vida si te impacta un disparo, el rayo o un enemigo llega a tu fila.";

    color(10);
    gotoxy(18, 20);
    cout << "Presiona cualquier tecla para regresar al menu...";
    color(7);
    getch();
}

/*
 * Funcion: dibujarNaveJugador
 * Que hace: Dibuja la nave del jugador en la posicion (x, y) con el color indicado.
 * Que recibe: int x (columna del sprite), int y (fila), int col (color).
 * Que retorna: Nada (void).
 */
void dibujarNaveJugador(int x, int y, int col) {
    color(col);
    gotoxy(x, y);
    cout << " _^_ ";
    color(11);
    gotoxy(x, y + 1);
    cout << "/[O]\\";
    color(col);
    gotoxy(x, y + 2);
    cout << "d/ \\b";
    color(7);
}

/*
 * Funcion: borrarNaveJugador
 * Que hace: Borra la nave del jugador en la posicion (x, y) para evitar rastros.
 * Que recibe: int x (columna del sprite), int y (fila).
 * Que retorna: Nada (void).
 */
void borrarNaveJugador(int x, int y) {
    color(7);
    gotoxy(x, y);
    cout << "     ";
    gotoxy(x, y + 1);
    cout << "     ";
    gotoxy(x, y + 2);
    cout << "     ";
}

/*
 * Funcion: moverJugadorHorizontal
 * Que hace: Mueve un sprite horizontal de ancho dado en dx columnas dentro de [LIM_IZQ, LIM_DER].
 * Que recibe: int &x, int y, int dx, int anchoSprite, bool esJefe, int colSprite.
 * Que retorna: bool (true si se movio, false si estaba en el borde).
 */
bool moverJugadorHorizontal(int &x, int y, int dx, int anchoSprite, bool esJefe, int colSprite) {
    int nuevaX = x + dx;
    if (nuevaX < LIM_IZQ) nuevaX = LIM_IZQ;
    if (nuevaX > LIM_DER - anchoSprite + 1) nuevaX = LIM_DER - anchoSprite + 1;
    if (nuevaX == x) return false;

    if (esJefe) {
        color(7);
        for (int f = 0; f < 3; f++) {
            gotoxy(x, y + f);
            cout << "                  ";
        }
        x = nuevaX;
        color(colSprite);
        gotoxy(x, y);
        cout << "  __/[========]\\__";
        gotoxy(x, y + 1);
        cout << "<[=(O)=]==[=(O)=]>";
        gotoxy(x, y + 2);
        cout << "  \\__[VVV][VVV]__/";
        color(7);
    } else {
        borrarNaveJugador(x, y);
        x = nuevaX;
        dibujarNaveJugador(x, y, colSprite);
    }
    return true;
}

/*
 * Funcion: dibujarHudCampana
 * Que hace: Actualiza la barra superior de estado en el modo Campana.
 * Que recibe: int nivel, int puntos, int vidas, bool esJefe, int vidaJefe, int vidaMaxJefe.
 * Que retorna: Nada (void).
 */
void dibujarHudCampana(int nivel, int puntos, int vidas, bool esJefe, int vidaJefe, int vidaMaxJefe) {
    limpiarLinea(1, 79, FILA_HUD);
    color(11);
    gotoxy(2, FILA_HUD);
    cout << "NIVEL " << nivel << "/10";
    if (esJefe) {
        color(12);
        cout << " [JEFE]";
    }

    color(14);
    gotoxy(21, FILA_HUD);
    cout << "PTS: " << setfill('0') << setw(4) << puntos << setfill(' ');

    color(10);
    gotoxy(34, FILA_HUD);
    cout << "VIDAS: ";
    for (int i = 0; i < vidas; i++) {
        cout << "^ ";
    }

    if (esJefe) {
        int bloquesTotal = 14;
        int llenos = (vidaJefe > 0) ? (vidaJefe * bloquesTotal) / vidaMaxJefe : 0;
        if (vidaJefe > 0 && llenos == 0) llenos = 1;
        color(12);
        gotoxy(49, FILA_HUD);
        cout << "JEFE:[";
        for (int b = 0; b < bloquesTotal; b++) {
            cout << (b < llenos ? '#' : '-');
        }
        cout << "]";
    } else {
        color(8);
        gotoxy(65, FILA_HUD);
        cout << "[ESC] Salir";
    }
    color(7);
}

/*
 * Funcion: crearFormacion
 * Que hace: Inicializa las posiciones, tipo, vida y estado activo de los enemigos segun el nivel.
 * Que recibe: int nivel, int ex[], int ey[], int etipo[], int evida[], bool evivo[], int &cantidad.
 * Que retorna: Nada (void).
 */
void crearFormacion(int nivel, int ex[], int ey[], int etipo[], int evida[], bool evivo[], int &cantidad) {
    for (int i = 0; i < MAX_ENEMIGOS; i++) {
        evivo[i] = false;
        ex[i] = 0;
        ey[i] = 0;
        etipo[i] = 1;
        evida[i] = 0;
    }

    if (nivel == 10) {
        cantidad = 2;
        ex[0] = 10; ey[0] = 6; etipo[0] = 2; evida[0] = 2; evivo[0] = true;
        ex[1] = 65; ey[1] = 6; etipo[1] = 2; evida[1] = 2; evivo[1] = true;
        return;
    }

    int filas = 1;
    int porFila = 6;
    if (nivel >= 3 && nivel <= 4) {
        filas = 2;
        porFila = 5;
    } else if (nivel >= 5 && nivel <= 6) {
        filas = 2;
        porFila = 6;
    } else if (nivel >= 7 && nivel <= 9) {
        filas = 3;
        porFila = 6;
    }

    cantidad = filas * porFila;
    if (cantidad > MAX_ENEMIGOS) cantidad = MAX_ENEMIGOS;

    int idx = 0;
    for (int f = 0; f < filas; f++) {
        for (int c = 0; c < porFila && idx < cantidad; c++) {
            ex[idx] = 10 + c * 9;
            ey[idx] = 4 + f * 3;
            if (nivel >= 3 && f == 0 && c % 2 == 0) {
                etipo[idx] = 2;
                evida[idx] = 2;
            } else if (nivel >= 5 && f == 1 && c == 2) {
                etipo[idx] = 2;
                evida[idx] = 2;
            } else {
                etipo[idx] = 1;
                evida[idx] = 1;
            }
            evivo[idx] = true;
            idx++;
        }
    }
}

/*
 * Funcion: moverFormacion
 * Que hace: Borra y mueve la formacion de enemigos lateralmente y baja una fila al tocar un borde.
 * Que recibe: int ex[], int ey[], const int etipo[], const bool evivo[], const bool epicada[], int cantidad, int &dirX, bool bajar.
 * Que retorna: Nada (void).
 */
void moverFormacion(int ex[], int ey[], const int etipo[], const bool evivo[], const bool epicada[], int cantidad, int &dirX, bool bajar) {
    for (int i = 0; i < cantidad; i++) {
        if (evivo[i] && !epicada[i]) {
            gotoxy(ex[i], ey[i]);
            cout << "    ";
        }
    }

    bool tocaBorde = false;
    for (int i = 0; i < cantidad; i++) {
        if (evivo[i] && !epicada[i]) {
            int nextX = ex[i] + dirX;
            if (nextX <= LIM_IZQ || nextX + 3 >= LIM_DER) {
                tocaBorde = true;
                break;
            }
        }
    }

    if (tocaBorde) {
        dirX = -dirX;
        if (bajar) {
            for (int i = 0; i < cantidad; i++) {
                if (evivo[i] && !epicada[i] && ey[i] + 1 <= FILA_JUGADOR) {
                    ey[i] += 1;
                }
            }
        }
    } else {
        for (int i = 0; i < cantidad; i++) {
            if (evivo[i] && !epicada[i]) {
                ex[i] += dirX;
            }
        }
    }

    for (int i = 0; i < cantidad; i++) {
        if (evivo[i] && !epicada[i]) {
            if (etipo[i] == 2) {
                color(13);
                gotoxy(ex[i], ey[i]);
                cout << "{#}#";
            } else {
                color(14);
                gotoxy(ex[i], ey[i]);
                cout << "<v> ";
            }
        }
    }
    color(7);
}

/*
 * Funcion: actualizarPicadas
 * Que hace: Gestiona los enemigos que se lanzan en picada en niveles 7-9 y su regreso o limpieza.
 * Que recibe: int ex[], int ey[], int eorigY[], const int etipo[], bool evivo[], bool epicada[], int cantidad, int navX, int ciclo.
 * Que retorna: Nada (void).
 */
void actualizarPicadas(int ex[], int ey[], int eorigY[], const int etipo[], bool evivo[], bool epicada[], int cantidad, int navX, int ciclo) {
    int picadaActiva = -1;
    for (int i = 0; i < cantidad; i++) {
        if (evivo[i] && epicada[i]) {
            picadaActiva = i;
            break;
        }
    }

    if (picadaActiva == -1 && ciclo % 55 == 0 && (rand() % 100) < 50) {
        int vivos[MAX_ENEMIGOS];
        int cantVivos = 0;
        for (int i = 0; i < cantidad; i++) {
            if (evivo[i]) {
                vivos[cantVivos++] = i;
            }
        }
        if (cantVivos > 0) {
            int idxElegido = vivos[rand() % cantVivos];
            epicada[idxElegido] = true;
            eorigY[idxElegido] = ey[idxElegido];
            picadaActiva = idxElegido;
        }
    }

    if (picadaActiva != -1 && ciclo % 3 == 0) {
        int i = picadaActiva;
        if (!evivo[i]) {
            epicada[i] = false;
            return;
        }

        gotoxy(ex[i], ey[i]);
        cout << "    ";

        ey[i] += 1;
        int centroJugador = navX + 2;
        if (ex[i] + 1 < centroJugador && ex[i] + 4 < LIM_DER) {
            ex[i] += 1;
        } else if (ex[i] + 1 > centroJugador && ex[i] - 1 > LIM_IZQ) {
            ex[i] -= 1;
        }

        if (ey[i] >= FILA_SUELO) {
            ey[i] = (eorigY[i] < 4) ? 4 : eorigY[i];
            if (ex[i] < LIM_IZQ + 4) ex[i] = LIM_IZQ + 4;
            if (ex[i] > LIM_DER - 8) ex[i] = LIM_DER - 8;
            epicada[i] = false;
        }

        if (evivo[i]) {
            color(epicada[i] ? 12 : (etipo[i] == 2 ? 13 : 14));
            gotoxy(ex[i], ey[i]);
            if (etipo[i] == 2) {
                cout << "{#}#";
            } else {
                cout << "<v> ";
            }
            color(7);
        }
    }
}

/*
 * Funcion: moverDisparos
 * Que hace: Avanza los proyectiles del jugador hacia arriba y los enemigos/jefe hacia abajo.
 * Que recibe: int jx[], int jy[], bool jAct[], int ex[], int ey[], bool eAct[].
 * Que retorna: Nada (void).
 */
void moverDisparos(int jx[], int jy[], bool jAct[], int ex[], int ey[], bool eAct[]) {
    for (int i = 0; i < MAX_DIS_JUG; i++) {
        if (jAct[i]) {
            gotoxy(jx[i], jy[i]);
            cout << ' ';
            jy[i]--;
            if (jy[i] <= 2) {
                jAct[i] = false;
            } else {
                color(11);
                gotoxy(jx[i], jy[i]);
                cout << '|';
                color(7);
            }
        }
    }

    for (int i = 0; i < MAX_DIS_ENE; i++) {
        if (eAct[i]) {
            gotoxy(ex[i], ey[i]);
            cout << ' ';
            ey[i]++;
            if (ey[i] >= FILA_SUELO) {
                eAct[i] = false;
            } else {
                color(12);
                gotoxy(ex[i], ey[i]);
                cout << '!';
                color(7);
            }
        }
    }
}

/*
 * Funcion: hayImpacto
 * Que hace: Verifica si un proyectil en (bx, by) colisiona con una entidad horizontal de ancho dado.
 * Que recibe: int bx, int by, int x, int y, int ancho.
 * Que retorna: bool (true si hay colision, false en caso contrario).
 */
bool hayImpacto(int bx, int by, int x, int y, int ancho) {
    if (by == y && bx >= x && bx < x + ancho) {
        return true;
    }
    return false;
}

/*
 * Funcion: dibujarJefe
 * Que hace: Dibuja o limpia la nave del jefe en la posicion (x, y) con el color indicado.
 * Que recibe: int x, int y, int col, bool borrar.
 * Que retorna: Nada (void).
 */
void dibujarJefe(int x, int y, int col, bool borrar) {
    if (borrar) {
        color(7);
        for (int f = 0; f < 3; f++) {
            gotoxy(x, y + f);
            cout << "                  ";
        }
        return;
    }

    color(col);
    gotoxy(x, y);
    cout << "  __/[========]\\__";
    gotoxy(x, y + 1);
    cout << "<[=(O)=]==[=(O)=]>";
    gotoxy(x, y + 2);
    cout << "  \\__[VVV][VVV]__/";
    color(7);
}

/*
 * Funcion: rayoBarredor
 * Que hace: Gestiona el aviso de parpadeo, el rayo vertical de 7 columnas y el dano al jugador.
 * Que recibe: int rayoX, int rayoY, int anchoRayo, bool activo, bool limpiar.
 * Que retorna: Nada (void).
 */
void rayoBarredor(int rayoX, int rayoY, int anchoRayo, bool activo, bool limpiar) {
    int inicioX = rayoX;
    if (inicioX < LIM_IZQ) inicioX = LIM_IZQ;
    int finX = inicioX + anchoRayo - 1;
    if (finX > LIM_DER) {
        finX = LIM_DER;
        inicioX = finX - anchoRayo + 1;
        if (inicioX < LIM_IZQ) inicioX = LIM_IZQ;
    }

    if (limpiar) {
        color(7);
        for (int y = rayoY; y < FILA_SUELO; y++) {
            for (int x = inicioX; x <= finX; x++) {
                gotoxy(x, y);
                cout << ' ';
            }
        }
        return;
    }

    if (activo) {
        color(12);
        for (int y = rayoY; y < FILA_SUELO; y++) {
            for (int x = inicioX; x <= finX; x++) {
                gotoxy(x, y);
                cout << (x % 2 == 0 ? '#' : '|');
            }
        }
        color(7);
    }
}

/*
 * Funcion: jugarNivel
 * Que hace: Ejecuta el bucle completo de un nivel de Campana (niveles 1 a 9 o nivel 10 con jefe).
 * Que recibe: int nivel, int &vidas, int &puntos, bool &salioMenu.
 * Que retorna: bool (true si se supera el nivel, false si se pierden las vidas o se sale).
 */
bool jugarNivel(int nivel, int &vidas, int &puntos, bool &salioMenu) {
    system("cls");
    salioMenu = false;

    bool esJefe = (nivel == 10);
    int vidaJefe = VIDA_JEFE_CAMPANA;
    int jefeX = 31;
    int jefeY = 3;
    int dirJefe = 1;

    int ex[MAX_ENEMIGOS], ey[MAX_ENEMIGOS], eorigY[MAX_ENEMIGOS], etipo[MAX_ENEMIGOS], evida[MAX_ENEMIGOS];
    bool evivo[MAX_ENEMIGOS], epicada[MAX_ENEMIGOS];
    for (int i = 0; i < MAX_ENEMIGOS; i++) {
        eorigY[i] = 0;
        epicada[i] = false;
    }
    int cantEnemigos = 0;
    crearFormacion(nivel, ex, ey, etipo, evida, evivo, cantEnemigos);

    int jx[MAX_DIS_JUG], jy[MAX_DIS_JUG];
    bool jAct[MAX_DIS_JUG];
    for (int i = 0; i < MAX_DIS_JUG; i++) jAct[i] = false;

    int edx[MAX_DIS_ENE], edy[MAX_DIS_ENE];
    bool eAct[MAX_DIS_ENE];
    for (int i = 0; i < MAX_DIS_ENE; i++) eAct[i] = false;

    int navX = 37;
    int dirForm = 1;
    int ciclo = 0;

    // Velocidad de formacion y cadencia/probabilidad de disparo ajustadas por tramo de nivel
    int velForm = 22;
    int intervaloDisparo = 24;
    int probDisparo = 6;

    if (nivel <= 2) {
        velForm = (nivel == 1) ? 24 : 21;
        intervaloDisparo = 26;
        probDisparo = (nivel == 1) ? 5 : 7;
    } else if (nivel <= 4) {
        velForm = (nivel == 3) ? 16 : 14;
        intervaloDisparo = 16;
        probDisparo = (nivel == 3) ? 16 : 20;
    } else if (nivel <= 6) {
        velForm = (nivel == 5) ? 12 : 10;
        intervaloDisparo = 14;
        probDisparo = (nivel == 5) ? 22 : 26;
    } else if (nivel <= 9) {
        velForm = (nivel == 7) ? 8 : (nivel == 8 ? 7 : 6);
        intervaloDisparo = 12;
        probDisparo = (nivel == 7) ? 22 : (nivel == 8 ? 26 : 30);
    } else {
        velForm = 10;
        intervaloDisparo = 12;
        probDisparo = 24;
    }

    time_t ultimoEspecial = time(0);
    bool preparandoRayo = false;
    bool rayoActivo = false;
    time_t inicioFaseRayo = 0;
    int rayoX = 36;
    int dirRayo = 1;
    bool danoRayoAplicado = false;

    dibujarMarcoEscena();
    color(8);
    gotoxy(3, 24);
    cout << "A/D o Flechas: mover   W/Espacio: disparar   ESC: menu";
    color(7);

    dibujarHudCampana(nivel, puntos, vidas, esJefe, vidaJefe, VIDA_JEFE_CAMPANA);
    dibujarNaveJugador(navX, FILA_JUGADOR, 10);

    bool nivelActivo = true;
    bool superado = false;

    while (nivelActivo) {
        ciclo++;

        // 1. Control directo y fluido del jugador
        while (kbhit()) {
            int t = getch();
            if (t == 27) {
                salioMenu = true;
                nivelActivo = false;
                break;
            }
            if (t == 224) {
                t = getch();
            }
            if (t == 'a' || t == 'A' || t == 75) {
                moverJugadorHorizontal(navX, FILA_JUGADOR, -2, 5, false, 10);
            } else if (t == 'd' || t == 'D' || t == 77) {
                moverJugadorHorizontal(navX, FILA_JUGADOR, 2, 5, false, 10);
            } else if (t == 'w' || t == 'W' || t == ' ') {
                for (int i = 0; i < MAX_DIS_JUG; i++) {
                    if (!jAct[i]) {
                        jAct[i] = true;
                        jx[i] = navX + 2;
                        jy[i] = FILA_JUGADOR - 1;
                        break;
                    }
                }
            }
        }

        if (!nivelActivo) break;

        // 2. Mover formacion, picadas (niveles 7-9) y/o jefe
        if (ciclo % velForm == 0) {
            bool bajaFila = (nivel >= 5);
            moverFormacion(ex, ey, etipo, evivo, epicada, cantEnemigos, dirForm, bajaFila);
        }

        if (nivel >= 7 && nivel <= 9) {
            actualizarPicadas(ex, ey, eorigY, etipo, evivo, epicada, cantEnemigos, navX, ciclo);
        }

        if (esJefe && ciclo % 3 == 0) {
            int nextJefeX = jefeX + dirJefe;
            if (nextJefeX <= LIM_IZQ || nextJefeX + 18 >= LIM_DER) {
                dirJefe = -dirJefe;
                nextJefeX = jefeX + dirJefe;
            }
            if (nextJefeX != jefeX) {
                dibujarJefe(jefeX, jefeY, 13, true);
                jefeX = nextJefeX;
                dibujarJefe(jefeX, jefeY, 13, false);
            }
        }

        // Disparos de enemigos segun cadencia y probabilidad del nivel
        if (ciclo % intervaloDisparo == 0) {
            for (int i = 0; i < cantEnemigos; i++) {
                if (evivo[i] && (rand() % 100) < probDisparo) {
                    for (int d = 0; d < MAX_DIS_ENE; d++) {
                        if (!eAct[d]) {
                            eAct[d] = true;
                            edx[d] = ex[i] + 1;
                            edy[d] = ey[i] + 1;
                            break;
                        }
                    }
                }
            }

            if (esJefe && (rand() % 100) < 35) {
                int offsets[3] = {2, 9, 16};
                int colocados = 0;
                for (int d = 0; d < MAX_DIS_ENE && colocados < 3; d++) {
                    if (!eAct[d]) {
                        eAct[d] = true;
                        edx[d] = jefeX + offsets[colocados];
                        edy[d] = jefeY + 3;
                        colocados++;
                    }
                }
            }
        }

        // Ataque especial Rayo Barredor del Jefe Final
        if (esJefe) {
            int intervalo = (vidaJefe < VIDA_JEFE_CAMPANA / 2) ? 6 : 10;
            bool movil = (vidaJefe < VIDA_JEFE_CAMPANA / 2);
            time_t ahora = time(0);

            if (!preparandoRayo && !rayoActivo && difftime(ahora, ultimoEspecial) >= intervalo) {
                preparandoRayo = true;
                inicioFaseRayo = ahora;
                rayoX = jefeX + 5;
                danoRayoAplicado = false;
            }

            if (preparandoRayo) {
                int colParpadeo = ((ciclo / 2) % 2 == 0) ? 12 : 14;
                dibujarJefe(jefeX, jefeY, colParpadeo, false);
                if (difftime(ahora, inicioFaseRayo) >= 2.0) {
                    preparandoRayo = false;
                    rayoActivo = true;
                    inicioFaseRayo = ahora;
                }
            } else if (rayoActivo) {
                if (movil && ciclo % 2 == 0) {
                    rayoBarredor(rayoX, jefeY + 3, 7, false, true);
                    rayoX += dirRayo * 2;
                    if (rayoX <= LIM_IZQ) {
                        rayoX = LIM_IZQ;
                        dirRayo = 1;
                    } else if (rayoX + 6 >= LIM_DER) {
                        rayoX = LIM_DER - 6;
                        dirRayo = -1;
                    }
                }
                rayoBarredor(rayoX, jefeY + 3, 7, true, false);

                if (!danoRayoAplicado && navX + 4 >= rayoX && navX <= rayoX + 6) {
                    vidas--;
                    danoRayoAplicado = true;
                    dibujarHudCampana(nivel, puntos, vidas, esJefe, vidaJefe, VIDA_JEFE_CAMPANA);
                    if (vidas <= 0) {
                        nivelActivo = false;
                    }
                }

                if (difftime(ahora, inicioFaseRayo) >= 1.5) {
                    rayoBarredor(rayoX, jefeY + 3, 7, false, true);
                    rayoActivo = false;
                    ultimoEspecial = time(0);
                }
            }
        }

        moverDisparos(jx, jy, jAct, edx, edy, eAct);

        // 3. Revisar choques
        for (int i = 0; i < MAX_DIS_JUG; i++) {
            if (!jAct[i]) continue;

            for (int e = 0; e < cantEnemigos; e++) {
                if (evivo[e] && hayImpacto(jx[i], jy[i], ex[e], ey[e], 4)) {
                    jAct[i] = false;
                    gotoxy(jx[i], jy[i]);
                    cout << ' ';
                    evida[e]--;
                    if (evida[e] <= 0) {
                        evivo[e] = false;
                        epicada[e] = false;
                        gotoxy(ex[e], ey[e]);
                        cout << "    ";
                        puntos += (etipo[e] == 2 ? 150 : 100);
                    } else {
                        puntos += 50;
                    }
                    dibujarHudCampana(nivel, puntos, vidas, esJefe, vidaJefe, VIDA_JEFE_CAMPANA);
                    break;
                }
            }

            if (esJefe && jAct[i]) {
                if (jy[i] >= jefeY && jy[i] <= jefeY + 2 && jx[i] >= jefeX && jx[i] < jefeX + 18) {
                    jAct[i] = false;
                    gotoxy(jx[i], jy[i]);
                    cout << ' ';
                    vidaJefe--;
                    puntos += 100;
                    dibujarHudCampana(nivel, puntos, vidas, esJefe, vidaJefe, VIDA_JEFE_CAMPANA);
                    if (vidaJefe <= 0) {
                        superado = true;
                        nivelActivo = false;
                    }
                }
            }
        }

        for (int d = 0; d < MAX_DIS_ENE && nivelActivo; d++) {
            if (eAct[d]) {
                bool golpeNave = false;
                for (int fila = 0; fila < 3; fila++) {
                    if (hayImpacto(edx[d], edy[d], navX, FILA_JUGADOR + fila, 5)) {
                        golpeNave = true;
                        break;
                    }
                }
                if (golpeNave) {
                    eAct[d] = false;
                    gotoxy(edx[d], edy[d]);
                    cout << ' ';
                    vidas--;
                    dibujarHudCampana(nivel, puntos, vidas, esJefe, vidaJefe, VIDA_JEFE_CAMPANA);
                    if (vidas <= 0) {
                        nivelActivo = false;
                    }
                }
            }
        }

        // Colision o llegada de enemigo a la fila de la nave
        for (int e = 0; e < cantEnemigos && nivelActivo; e++) {
            if (evivo[e] && ey[e] >= FILA_JUGADOR) {
                evivo[e] = false;
                epicada[e] = false;
                gotoxy(ex[e], ey[e]);
                cout << "    ";
                vidas--;
                dibujarHudCampana(nivel, puntos, vidas, esJefe, vidaJefe, VIDA_JEFE_CAMPANA);
                if (vidas <= 0) {
                    nivelActivo = false;
                }
            }
        }

        if (!esJefe && nivelActivo) {
            bool quedanVivos = false;
            for (int e = 0; e < cantEnemigos; e++) {
                if (evivo[e]) {
                    quedanVivos = true;
                    break;
                }
            }
            if (!quedanVivos) {
                superado = true;
                nivelActivo = false;
            }
        }

        // 4. Dibujar entidades activas
        if (esJefe && !preparandoRayo) {
            dibujarJefe(jefeX, jefeY, 13, false);
        }
        dibujarNaveJugador(navX, FILA_JUGADOR, 10);

        // 5. Pausa de cuadro rapida y estable
        Sleep(25);
    }

    return superado;
}

/*
 * Funcion: elegirMapaDuelo
 * Que hace: Permite elegir entre el mapa de Espacio Abierto o Cinturon de Asteroides.
 * Que recibe: Nada (void).
 * Que retorna: int (1 para Espacio Abierto, 2 para Cinturon de Asteroides).
 */
int elegirMapaDuelo() {
    system("cls");
    color(11);
    gotoxy(22, 5);
    cout << "=== SELECCION DE MAPA - DUELO ===";
    color(15);
    gotoxy(16, 9);
    cout << "1. Espacio Abierto (sin obstaculos)";
    gotoxy(16, 11);
    cout << "2. Cinturon de Asteroides (bloquean disparos, 3 impactos)";
    color(14);
    gotoxy(16, 14);
    cout << "Elija mapa (1-2): ";
    gotoxy(34, 14);
    return leerOpcionMenu(1, 2);
}

/*
 * Funcion: dibujarHudDuelo
 * Que hace: Dibuja el marcador superior del modo Duelo de 2 jugadores.
 * Que recibe: int mapa, int vidasJ1, int vidaJ2, int segRestantes.
 * Que retorna: Nada (void).
 */
void dibujarHudDuelo(int mapa, int vidasJ1, int vidaJ2, int segRestantes) {
    limpiarLinea(1, 79, FILA_HUD);
    color(11);
    gotoxy(2, FILA_HUD);
    cout << "DUELO M" << mapa;

    color(10);
    gotoxy(13, FILA_HUD);
    cout << "J1:" << vidasJ1 << "v";

    int bloques = 12;
    int llenos = (vidaJ2 > 0) ? (vidaJ2 * bloques) / VIDA_JEFE_DUELO : 0;
    if (vidaJ2 > 0 && llenos == 0) llenos = 1;
    color(12);
    gotoxy(22, FILA_HUD);
    cout << "JEFE:[";
    for (int i = 0; i < bloques; i++) {
        cout << (i < llenos ? '#' : '-');
    }
    cout << "]";

    color(14);
    gotoxy(43, FILA_HUD);
    if (segRestantes <= 0) {
        color(10);
        cout << "ESPECIAL: LISTO ";
    } else {
        cout << "ESPECIAL: " << segRestantes << "s    ";
    }

    color(8);
    gotoxy(65, FILA_HUD);
    cout << "[ESC] Salir";
    color(7);
}

/*
 * Funcion: jugarDuelo
 * Que hace: Ejecuta el bucle de 2 jugadores en un teclado (Nave vs Jefe) y retorna el ganador.
 * Que recibe: int mapa (1 o 2), bool &salioMenu.
 * Que retorna: int (1 si gana Jugador 1, 2 si gana Jugador 2, 0 si salio con ESC).
 */
int jugarDuelo(int mapa, bool &salioMenu) {
    system("cls");
    salioMenu = false;

    int navX = 37;
    int vidasJ1 = 3;

    int jefeX = 31;
    int jefeY = 3;
    int vidaJ2 = VIDA_JEFE_DUELO;

    int j1x[MAX_DIS_JUG], j1y[MAX_DIS_JUG];
    bool j1Act[MAX_DIS_JUG];
    for (int i = 0; i < MAX_DIS_JUG; i++) j1Act[i] = false;

    int j2x[MAX_DIS_ENE], j2y[MAX_DIS_ENE];
    bool j2Act[MAX_DIS_ENE];
    for (int i = 0; i < MAX_DIS_ENE; i++) j2Act[i] = false;

    int ax[MAX_ASTEROIDES], ay[MAX_ASTEROIDES], aVida[MAX_ASTEROIDES];
    bool aVivo[MAX_ASTEROIDES];
    int cantAst = 0;

    if (mapa == 2) {
        cantAst = 6;
        int posX[6] = {12, 27, 42, 57, 20, 49};
        int posY[6] = {11, 11, 11, 11, 15, 15};
        for (int i = 0; i < cantAst; i++) {
            ax[i] = posX[i];
            ay[i] = posY[i];
            aVida[i] = 3;
            aVivo[i] = true;
            color(14);
            gotoxy(ax[i], ay[i]);
            cout << "(###)";
        }
        color(7);
    }

    dibujarMarcoEscena();
    color(8);
    gotoxy(2, 24);
    cout << "J1: A/D mover, W tiro | J2: Flechas Izq/Der mover, Arriba tiro, Abajo esp";
    color(7);

    dibujarJefe(jefeX, jefeY, 13, false);
    dibujarNaveJugador(navX, FILA_JUGADOR, 10);

    time_t ultimoEspecialJ2 = time(0) - COOLDOWN_ESPECIAL_DUELO;
    int ganador = 0;

    while (ganador == 0 && !salioMenu) {
        time_t ahora = time(0);
        int transcurrido = static_cast<int>(difftime(ahora, ultimoEspecialJ2));
        int restante = COOLDOWN_ESPECIAL_DUELO - transcurrido;
        if (restante < 0) restante = 0;

        dibujarHudDuelo(mapa, vidasJ1, vidaJ2, restante);

        // Control directo y fluido de J1 y J2
        while (kbhit()) {
            int tecla = getch();
            if (tecla == 27) {
                salioMenu = true;
                break;
            }

            if (tecla == 224) {
                tecla = getch();
                switch (tecla) {
                    case 75: // Flecha izquierda -> J2 mueve izquierda
                        moverJugadorHorizontal(jefeX, jefeY, -2, 18, true, 13);
                        break;
                    case 77: // Flecha derecha -> J2 mueve derecha
                        moverJugadorHorizontal(jefeX, jefeY, 2, 18, true, 13);
                        break;
                    case 72: // Flecha arriba -> J2 disparo normal
                        for (int i = 0; i < MAX_DIS_ENE; i++) {
                            if (!j2Act[i]) {
                                j2Act[i] = true;
                                j2x[i] = jefeX + 9;
                                j2y[i] = jefeY + 3;
                                break;
                            }
                        }
                        break;
                    case 80: // Flecha abajo -> J2 ataque especial (rafaga de 3 tiros)
                        if (restante == 0) {
                            int offsets[3] = {3, 9, 15};
                            int puestos = 0;
                            for (int i = 0; i < MAX_DIS_ENE && puestos < 3; i++) {
                                if (!j2Act[i]) {
                                    j2Act[i] = true;
                                    j2x[i] = jefeX + offsets[puestos];
                                    j2y[i] = jefeY + 3;
                                    puestos++;
                                }
                            }
                            ultimoEspecialJ2 = time(0);
                        }
                        break;
                }
            } else {
                switch (tecla) {
                    case 'a':
                    case 'A':
                        moverJugadorHorizontal(navX, FILA_JUGADOR, -2, 5, false, 10);
                        break;
                    case 'd':
                    case 'D':
                        moverJugadorHorizontal(navX, FILA_JUGADOR, 2, 5, false, 10);
                        break;
                    case 'w':
                    case 'W':
                        for (int i = 0; i < MAX_DIS_JUG; i++) {
                            if (!j1Act[i]) {
                                j1Act[i] = true;
                                j1x[i] = navX + 2;
                                j1y[i] = FILA_JUGADOR - 1;
                                break;
                            }
                        }
                        break;
                }
            }
        }

        if (salioMenu) break;

        moverDisparos(j1x, j1y, j1Act, j2x, j2y, j2Act);

        // Colision de disparos con asteroides en Mapa 2
        for (int i = 0; i < MAX_DIS_JUG; i++) {
            if (!j1Act[i]) continue;
            for (int a = 0; a < cantAst; a++) {
                if (aVivo[a] && hayImpacto(j1x[i], j1y[i], ax[a], ay[a], 5)) {
                    j1Act[i] = false;
                    gotoxy(j1x[i], j1y[i]);
                    cout << ' ';
                    aVida[a]--;
                    if (aVida[a] <= 0) {
                        aVivo[a] = false;
                        gotoxy(ax[a], ay[a]);
                        cout << "     ";
                    }
                    break;
                }
            }
        }

        for (int i = 0; i < MAX_DIS_ENE; i++) {
            if (!j2Act[i]) continue;
            for (int a = 0; a < cantAst; a++) {
                if (aVivo[a] && hayImpacto(j2x[i], j2y[i], ax[a], ay[a], 5)) {
                    j2Act[i] = false;
                    gotoxy(j2x[i], j2y[i]);
                    cout << ' ';
                    aVida[a]--;
                    if (aVida[a] <= 0) {
                        aVivo[a] = false;
                        gotoxy(ax[a], ay[a]);
                        cout << "     ";
                    }
                    break;
                }
            }
        }

        // Impactos de J1 contra el Jefe (J2)
        for (int i = 0; i < MAX_DIS_JUG; i++) {
            if (j1Act[i] && j1y[i] >= jefeY && j1y[i] <= jefeY + 2 && j1x[i] >= jefeX && j1x[i] < jefeX + 18) {
                j1Act[i] = false;
                gotoxy(j1x[i], j1y[i]);
                cout << ' ';
                vidaJ2--;
                if (vidaJ2 <= 0) {
                    ganador = 1;
                }
            }
        }

        // Impactos de J2 contra la Nave (J1)
        for (int i = 0; i < MAX_DIS_ENE && ganador == 0; i++) {
            if (j2Act[i]) {
                bool dio = false;
                for (int f = 0; f < 3; f++) {
                    if (hayImpacto(j2x[i], j2y[i], navX, FILA_JUGADOR + f, 5)) {
                        dio = true;
                        break;
                    }
                }
                if (dio) {
                    j2Act[i] = false;
                    gotoxy(j2x[i], j2y[i]);
                    cout << ' ';
                    vidasJ1--;
                    if (vidasJ1 <= 0) {
                        ganador = 2;
                    }
                }
            }
        }

        // Redibujar elementos activos
        for (int a = 0; a < cantAst; a++) {
            if (aVivo[a]) {
                color(aVida[a] == 3 ? 14 : (aVida[a] == 2 ? 6 : 12));
                gotoxy(ax[a], ay[a]);
                cout << "(###)";
            }
        }
        dibujarJefe(jefeX, jefeY, 13, false);
        dibujarNaveJugador(navX, FILA_JUGADOR, 10);
        color(7);

        Sleep(25);
    }

    return ganador;
}

/*
 * Funcion: pantallaFinal
 * Que hace: Muestra el resultado de la partida (victoria, derrota o ganador) y espera una tecla.
 * Que recibe: bool esDuelo, bool victoriaCampana, int ganadorDuelo, int puntos, int nivelAlcanzado.
 * Que retorna: Nada (void).
 */
void pantallaFinal(bool esDuelo, bool victoriaCampana, int ganadorDuelo, int puntos, int nivelAlcanzado) {
    system("cls");

    color(11);
    gotoxy(18, 5);
    cout << "+-------------------------------------------+";

    if (esDuelo) {
        gotoxy(18, 6);
        cout << "|              FIN DEL DUELO                |";
        gotoxy(18, 7);
        cout << "+-------------------------------------------+";
        if (ganadorDuelo == 1) {
            color(10);
            gotoxy(24, 11);
            cout << "GANADOR: JUGADOR 1 (LA NAVE)";
        } else {
            color(12);
            gotoxy(24, 11);
            cout << "GANADOR: JUGADOR 2 (EL JEFE)";
        }
    } else {
        if (victoriaCampana) {
            gotoxy(18, 6);
            cout << "|            VICTORIA TOTAL                 |";
            gotoxy(18, 7);
            cout << "+-------------------------------------------+";
            color(10);
            gotoxy(20, 10);
            cout << "Derrotaste al Jefe Final en el Nivel 10";
        } else {
            gotoxy(18, 6);
            cout << "|             FIN DEL JUEGO                 |";
            gotoxy(18, 7);
            cout << "+-------------------------------------------+";
            color(12);
            gotoxy(27, 10);
            cout << "Nivel alcanzado: " << nivelAlcanzado << "/10";
        }
        color(14);
        gotoxy(27, 12);
        cout << "Puntaje final: " << puntos << " pts";
    }

    color(7);
    gotoxy(18, 16);
    cout << "Presiona cualquier tecla para volver al menu...";
    getch();
}

int main() {
    srand(static_cast<unsigned int>(time(0)));
    int recordSesion = 0;
    int opcion = 0;

    do {
        dibujarMenuPrincipal(recordSesion);
        opcion = leerOpcionMenu(1, 4);

        switch (opcion) {
            case 1: {
                int vidas = 3;
                int puntos = 0;
                int nivelActual = 1;
                bool salioMenu = false;
                bool ganoTodo = false;

                while (nivelActual <= 10 && vidas > 0 && !salioMenu) {
                    bool pasoNivel = jugarNivel(nivelActual, vidas, puntos, salioMenu);
                    if (salioMenu) {
                        break;
                    }
                    if (pasoNivel) {
                        if (nivelActual == 10) {
                            ganoTodo = true;
                            break;
                        }
                        nivelActual++;
                        system("cls");
                        color(10);
                        gotoxy(22, 11);
                        cout << "Nivel superado. Preparando nivel " << nivelActual << "...";
                        color(7);
                        Sleep(1200);
                    } else {
                        break;
                    }
                }

                if (puntos > recordSesion) {
                    recordSesion = puntos;
                }

                if (!salioMenu) {
                    pantallaFinal(false, ganoTodo, 0, puntos, nivelActual);
                }
                break;
            }
            case 2: {
                bool salioMenu = false;
                int mapa = elegirMapaDuelo();
                int ganador = jugarDuelo(mapa, salioMenu);
                if (!salioMenu && ganador != 0) {
                    pantallaFinal(true, false, ganador, 0, 0);
                }
                break;
            }
            case 3:
                mostrarInstrucciones();
                break;
            case 4:
                system("cls");
                color(11);
                gotoxy(23, 11);
                cout << "Gracias por jugar Vanguardia Estelar.";
                color(7);
                gotoxy(0, 14);
                break;
        }
    } while (opcion != 4);

    return 0;
}
