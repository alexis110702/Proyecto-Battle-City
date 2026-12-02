#include "MapaCln.h"

using namespace System;
using namespace CadBattle;
using namespace ClnBattle;

Mapa^ MapaCln::Cargar(int nivel, int vidas, NivelDificultad dificultad) {
	array<String^>^ filas = NivelCad::Leer(nivel);
	Mapa^ mapa = gcnew Mapa();

	for (int f = 0; f < Config::Filas && f < filas->Length; f++) {
		String^ linea = filas[f];
		for (int c = 0; c < Config::Columnas && c < linea->Length; c++) {
			int x = c * Config::Celda;
			int y = f * Config::Celda;
			switch (linea[c]) {
			case L'L': mapa->Bloques->Add(gcnew Bloque(x, y, TipoBloque::Ladrillo)); break;
			case L'A': mapa->Bloques->Add(gcnew Bloque(x, y, TipoBloque::Acero)); break;
			case L'W': mapa->Bloques->Add(gcnew Bloque(x, y, TipoBloque::Agua)); break;
			case L'V': mapa->Bloques->Add(gcnew Bloque(x, y, TipoBloque::Arbusto)); break;
			case L'B': {
				Bloque^ b = gcnew Bloque(x, y, TipoBloque::Base);
				mapa->Base = b;
				mapa->Bloques->Add(b);
				break;
			}
			case L'J': mapa->TanqueJugador = gcnew Jugador(x, y); break;
			case L'E': mapa->ColumnasAparicion->Add(c); break;
			default: break;
			}
		}
	}

	if (mapa->Base == nullptr || mapa->TanqueJugador == nullptr)
		throw gcnew InvalidOperationException(String::Format(L"El nivel {0} debe tener una base (B) y un jugador (J).", nivel));

	mapa->TanqueJugador->Vidas = vidas;
	mapa->EnemigosPendientes = 6 + nivel * 2;      // 8, 10, 12 ... (dificultad normal)
	mapa->MaxSimultaneos = Config::MaxEnemigosSimultaneos;
	if (dificultad == NivelDificultad::Facil) {
		mapa->EnemigosPendientes -= 2;
		mapa->MaxSimultaneos = 3;
	}
	else if (dificultad == NivelDificultad::Dificil) {
		mapa->EnemigosPendientes += 3;
		mapa->MaxSimultaneos = 5;
	}
	mapa->TicksAparicion = 30;
	mapa->TicksPowerUp = 450;
	return mapa;
}

void MapaCln::Limpiar(Mapa^ mapa) {
	for (int i = mapa->Proyectiles->Count - 1; i >= 0; i--)
		if (!mapa->Proyectiles[i]->Activo) mapa->Proyectiles->RemoveAt(i);
	for (int i = mapa->PowerUps->Count - 1; i >= 0; i--)
		if (!mapa->PowerUps[i]->Activo) mapa->PowerUps->RemoveAt(i);
	for (int i = mapa->Enemigos->Count - 1; i >= 0; i--)
		if (!mapa->Enemigos[i]->Activo) mapa->Enemigos->RemoveAt(i);
	for (int i = mapa->Bloques->Count - 1; i >= 0; i--) {
		Bloque^ b = mapa->Bloques[i];
		// la base destruida se conserva para mostrar su explosion
		if (!b->Activo && b->Tipo != TipoBloque::Base) mapa->Bloques->RemoveAt(i);
	}
}
