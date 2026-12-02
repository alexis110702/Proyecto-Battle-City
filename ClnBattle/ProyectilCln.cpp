#include "ProyectilCln.h"
#include "BloqueCln.h"
#include "TanqueCln.h"

using namespace CadBattle;
using namespace ClnBattle;

bool ProyectilCln::ImpactarBloques(Mapa^ mapa, Proyectil^ p, NotificadorJuego^ eventos) {
	bool golpeo = false;
	for each (Bloque^ b in mapa->Bloques) {
		if (BloqueCln::DetieneProyectil(b) && b->Intersecta(p)) {
			BloqueCln::RecibirImpacto(b, p->DeJugador);   // el efecto depende del tipo de objeto
			golpeo = true;
			if (b->Activo && b->Tipo == TipoBloque::Acero && p->DeJugador)
				eventos->Notificar(TipoEvento::AceroGolpeado, p, 0);
			if (!b->Activo) {
				if (b->Tipo == TipoBloque::Ladrillo) eventos->Notificar(TipoEvento::LadrilloDestruido, b, 0);
				else if (b->Tipo == TipoBloque::Base) eventos->Notificar(TipoEvento::BaseDestruida, b, 0);
			}
		}
	}
	return golpeo;
}

void ProyectilCln::ImpactarTanques(Mapa^ mapa, EstadoJuego^ estado, Proyectil^ p, NotificadorJuego^ eventos) {
	if (p->DeJugador) {
		for each (Enemigo^ e in mapa->Enemigos) {
			if (e->Estado == EstadoTanque::Vivo && e->TicksNacimiento <= 0 && p->Intersecta(e)) {
				if (TanqueCln::Golpear(e)) {
					// combo: destrucciones seguidas dentro de una ventana de tiempo dan puntos extra
					estado->Combo = (estado->TicksCombo > 0) ? estado->Combo + 1 : 1;
					estado->TicksCombo = Config::TicksCombo;
					if (estado->Combo > estado->MejorCombo) estado->MejorCombo = estado->Combo;
					int bonus = (estado->Combo - 1) * Config::BonusCombo;
					estado->Puntuacion += e->Puntos + bonus;
					estado->Destruidos++;
					eventos->Notificar(TipoEvento::EnemigoDestruido, e, e->Puntos);
					if (estado->Combo >= 2)
						eventos->Notificar(TipoEvento::Combo, e->X + e->Ancho / 2, e->Y - 6, estado->Combo);
				}
				else {
					eventos->Notificar(TipoEvento::EnemigoGolpeado, e, e->Resistencia);
				}
				p->Activo = false;
				return;
			}
		}
	}
	else {
		Jugador^ j = mapa->TanqueJugador;
		if (j->Estado == EstadoTanque::Vivo && p->Intersecta(j)) {
			if (TanqueCln::Golpear(j)) eventos->Notificar(TipoEvento::JugadorGolpeado, j, j->Vidas - 1);
			p->Activo = false;
		}
	}
}

void ProyectilCln::Actualizar(Mapa^ mapa, EstadoJuego^ estado, NotificadorJuego^ eventos) {
	int n = mapa->Proyectiles->Count;
	for (int i = 0; i < n; i++) {
		Proyectil^ p = mapa->Proyectiles[i];
		if (!p->Activo) continue;

		if (p->Dir == Direccion::Arriba) p->Y -= p->Velocidad;
		else if (p->Dir == Direccion::Abajo) p->Y += p->Velocidad;
		else if (p->Dir == Direccion::Izquierda) p->X -= p->Velocidad;
		else p->X += p->Velocidad;

		// sale de los limites del escenario
		if (p->X + p->Ancho <= 0 || p->Y + p->Alto <= 0 || p->X >= mapa->AnchoPx || p->Y >= mapa->AltoPx) {
			p->Activo = false;
			continue;
		}
		if (ImpactarBloques(mapa, p, eventos)) {
			p->Activo = false;
			continue;
		}
		ImpactarTanques(mapa, estado, p, eventos);
	}

	// los proyectiles del jugador y de los enemigos se anulan entre si
	for (int i = 0; i < n; i++) {
		Proyectil^ a = mapa->Proyectiles[i];
		if (!a->Activo) continue;
		for (int k = i + 1; k < n; k++) {
			Proyectil^ b = mapa->Proyectiles[k];
			if (b->Activo && a->DeJugador != b->DeJugador && a->Intersecta(b)) {
				a->Activo = false;
				b->Activo = false;
				break;
			}
		}
	}
}
