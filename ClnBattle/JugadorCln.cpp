#include "JugadorCln.h"
#include "TanqueCln.h"

using namespace CadBattle;
using namespace ClnBattle;

void JugadorCln::Controlar(Mapa^ mapa, int dir, bool dispara, NotificadorJuego^ eventos) {
	Jugador^ j = mapa->TanqueJugador;
	if (j->Estado != EstadoTanque::Vivo) return;
	if (dir >= 0) TanqueCln::Mover(mapa, j, static_cast<Direccion>(dir));
	if (dispara && TanqueCln::Disparar(mapa, j, true))
		eventos->Notificar(TipoEvento::Disparo, j, 0);
}

void JugadorCln::Reaparecer(Jugador^ j) {
	j->X = j->XInicio;
	j->Y = j->YInicio;
	j->Dir = Direccion::Arriba;
	j->Estado = EstadoTanque::Vivo;
	j->Resistencia = 1;
	j->FrameExplosion = 0;
	j->Enfriamiento = 0;
	j->Velocidad = j->VelocidadBase;
	j->Capacidad = j->CapacidadBase;
	j->TicksVelocidad = 0;
	j->TicksDisparo = 0;
	j->TicksEscudo = 90;       // proteccion breve al reaparecer
}

void JugadorCln::Actualizar(Mapa^ mapa, EstadoJuego^ estado, NotificadorJuego^ eventos) {
	Jugador^ j = mapa->TanqueJugador;
	if (j->Estado == EstadoTanque::Vivo) {
		TanqueCln::ActualizarEfectos(j);
	}
	else if (j->Estado == EstadoTanque::Explotando) {
		if (TanqueCln::AvanzarExplosion(j)) {
			j->Vidas--;
			if (j->Vidas > 0) {
				Reaparecer(j);
				eventos->Notificar(TipoEvento::JugadorReaparecio, j, j->Vidas);
			}
			else {
				j->Estado = EstadoTanque::Destruido;
				j->Activo = false;
			}
		}
	}
}
