#include "PowerUpCln.h"
#include "AzarCln.h"

using namespace CadBattle;
using namespace ClnBattle;

void PowerUpCln::Aplicar(Tanque^ t, PowerUp^ p) {
	if (p->Efecto == TipoPowerUp::Velocidad) {
		t->TicksVelocidad = Config::DuracionEfecto;
		t->Velocidad = t->VelocidadBase + 2;
	}
	else if (p->Efecto == TipoPowerUp::Resistencia) {
		t->TicksEscudo = Config::DuracionEfecto;     // invulnerable mientras dure
	}
	else {
		t->TicksDisparo = Config::DuracionEfecto;    // dos proyectiles y recarga mas rapida
		t->Capacidad = t->CapacidadBase + 1;
	}
}

void PowerUpCln::Generar(Mapa^ mapa, NotificadorJuego^ eventos) {
	int celda = Config::Celda;
	for (int intento = 0; intento < 30; intento++) {
		int x = AzarCln::Instancia->Entre(0, mapa->Columnas) * celda;
		int y = AzarCln::Instancia->Entre(1, mapa->Filas - 2) * celda;

		bool libre = true;
		for each (Bloque^ b in mapa->Bloques) {
			if (b->Activo && b->Intersecta(x, y, celda, celda)) { libre = false; break; }
		}
		if (libre && mapa->TanqueJugador->Intersecta(x, y, celda, celda)) libre = false;
		if (libre) {
			for each (Enemigo^ e in mapa->Enemigos) {
				if (e->Intersecta(x, y, celda, celda)) { libre = false; break; }
			}
		}
		if (libre) {
			TipoPowerUp tipo = static_cast<TipoPowerUp>(AzarCln::Instancia->Entre(0, 3));
			PowerUp^ p = gcnew PowerUp(x, y, tipo);
			mapa->PowerUps->Add(p);
			eventos->Notificar(TipoEvento::PowerUpAparecio, p, static_cast<int>(tipo));
			return;
		}
	}
}

void PowerUpCln::Actualizar(Mapa^ mapa, EstadoJuego^ estado, NotificadorJuego^ eventos) {
	// aparicion periodica (maximo 2 en el mapa)
	mapa->TicksPowerUp--;
	if (mapa->TicksPowerUp <= 0) {
		if (mapa->PowerUps->Count < 2) Generar(mapa, eventos);
		mapa->TicksPowerUp = AzarCln::Instancia->Entre(450, 700);
	}

	for (int i = 0; i < mapa->PowerUps->Count; i++) {
		PowerUp^ p = mapa->PowerUps[i];
		if (!p->Activo) continue;

		p->Duracion--;
		if (p->Duracion <= 0) {
			p->Activo = false;
			continue;
		}

		// lo recoge el primer tanque que lo toque
		Jugador^ j = mapa->TanqueJugador;
		if (j->Estado == EstadoTanque::Vivo && p->Intersecta(j)) {
			Aplicar(j, p);
			estado->Puntuacion += 50;
			p->Activo = false;
			eventos->Notificar(TipoEvento::PowerUpRecogido, p, static_cast<int>(p->Efecto));
			continue;
		}
		for each (Enemigo^ e in mapa->Enemigos) {
			if (e->Estado == EstadoTanque::Vivo && e->TicksNacimiento <= 0 && p->Intersecta(e)) {
				Aplicar(e, p);
				p->Activo = false;
				break;
			}
		}
	}
}
