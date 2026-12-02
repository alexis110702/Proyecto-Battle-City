#pragma once

namespace CadBattle {
	/// Constantes del juego. Los tiempos estan en ticks del temporizador (30 ms).
	public ref class Config abstract sealed {
	public:
		literal int Celda = 40;                  // lado de una celda en pixeles
		literal int Filas = 13;
		literal int Columnas = 13;
		literal int TamProyectil = 10;
		literal int NivelesTotal = 3;
		literal int VidasIniciales = 3;
		literal int MaxEnemigosSimultaneos = 4;
		literal int TicksAparicion = 100;        // espera entre enemigos generados
		literal int DuracionEfecto = 300;        // duracion de un power-up en el tanque
		literal int DuracionPowerUp = 450;       // tiempo que un power-up queda en el mapa
		literal int TicksExplosion = 4;          // ticks por cuadro de la explosion (3 cuadros)
		literal int TicksNacimiento = 40;        // animacion de aparicion de un enemigo (estrella)
		literal int TicksPreparacion = 90;       // cuenta regresiva antes de empezar un nivel (~2.7 s)
		literal int TicksResumenNivel = 200;     // tiempo maximo de la pantalla de nivel completado
		literal int TamRanking = 5;              // cantidad de puestos del ranking
		literal int TicksCombo = 60;             // ventana de tiempo para encadenar destrucciones (~1.8 s)
		literal int BonusCombo = 50;             // puntos extra por cada eslabon del combo
	};
}
