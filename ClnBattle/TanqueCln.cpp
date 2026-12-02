#include "TanqueCln.h"
#include "BloqueCln.h"

using namespace System;
using namespace CadBattle;
using namespace ClnBattle;

bool TanqueCln::Choca(Tanque^ otro, Tanque^ t, int nx, int ny) {
	if (otro == nullptr || Object::ReferenceEquals(otro, t) || otro->Estado != EstadoTanque::Vivo)
		return false;
	// solo bloquea si el movimiento lo mete dentro del otro tanque (permite separarse si ya se tocaban)
	return otro->Intersecta(nx, ny, t->Ancho, t->Alto) && !otro->Intersecta(t);
}

bool TanqueCln::EstaBloqueado(Mapa^ mapa, Tanque^ t, int nx, int ny) {
	// limites del escenario
	if (nx < 0 || ny < 0 || nx + t->Ancho > mapa->AnchoPx || ny + t->Alto > mapa->AltoPx)
		return true;
	// obstaculos
	for each (Bloque^ b in mapa->Bloques) {
		if (BloqueCln::EsSolido(b) && b->Intersecta(nx, ny, t->Ancho, t->Alto))
			return true;
	}
	// otros tanques
	if (Choca(mapa->TanqueJugador, t, nx, ny)) return true;
	for each (Enemigo^ e in mapa->Enemigos) {
		if (Choca(e, t, nx, ny)) return true;
	}
	return false;
}

void TanqueCln::Alinear(Mapa^ mapa, Tanque^ t, bool horizontal) {
	// Al girar de eje se ajusta el tanque a la cuadricula para poder entrar en pasillos de una celda
	int celda = Config::Celda;
	if (horizontal) {
		int y = ((t->Y + celda / 2) / celda) * celda;
		if (!EstaBloqueado(mapa, t, t->X, y)) t->Y = y;
	}
	else {
		int x = ((t->X + celda / 2) / celda) * celda;
		if (!EstaBloqueado(mapa, t, x, t->Y)) t->X = x;
	}
}

bool TanqueCln::Mover(Mapa^ mapa, Tanque^ t, Direccion dir) {
	if (t->Estado != EstadoTanque::Vivo) return false;

	bool horizontal = (dir == Direccion::Izquierda || dir == Direccion::Derecha);
	bool eraHorizontal = (t->Dir == Direccion::Izquierda || t->Dir == Direccion::Derecha);
	if (horizontal != eraHorizontal) Alinear(mapa, t, horizontal);
	t->Dir = dir;

	int dx = 0, dy = 0;
	if (dir == Direccion::Arriba) dy = -1;
	else if (dir == Direccion::Abajo) dy = 1;
	else if (dir == Direccion::Izquierda) dx = -1;
	else dx = 1;

	bool movio = false;
	for (int paso = 0; paso < t->Velocidad; paso++) {
		int nx = t->X + dx;
		int ny = t->Y + dy;
		if (EstaBloqueado(mapa, t, nx, ny)) break;
		t->X = nx;
		t->Y = ny;
		movio = true;
	}
	return movio;
}

bool TanqueCln::Disparar(Mapa^ mapa, Tanque^ t, bool deJugador) {
	if (t->Estado != EstadoTanque::Vivo || t->Enfriamiento > 0) return false;

	int activos = 0;
	for each (Proyectil^ p in mapa->Proyectiles) {
		if (p->Activo && Object::ReferenceEquals(p->Dueno, t)) activos++;
	}
	if (activos >= t->Capacidad) return false;

	int tam = Config::TamProyectil;
	int px = t->X + t->Ancho / 2 - tam / 2;
	int py = t->Y + t->Alto / 2 - tam / 2;
	if (t->Dir == Direccion::Arriba) py = t->Y - tam;
	else if (t->Dir == Direccion::Abajo) py = t->Y + t->Alto;
	else if (t->Dir == Direccion::Izquierda) px = t->X - tam;
	else px = t->X + t->Ancho;

	int velocidad = deJugador ? 10 : 8;
	mapa->Proyectiles->Add(gcnew Proyectil(px, py, t->Dir, velocidad, t, deJugador));

	int recarga = t->Recarga;
	if (t->TicksDisparo > 0) recarga = recarga / 2;
	t->Enfriamiento = recarga;
	return true;
}

bool TanqueCln::Golpear(Tanque^ t) {
	if (t->Estado != EstadoTanque::Vivo) return false;
	if (t->TicksEscudo > 0) return false;       // el power-up de resistencia lo protege
	t->Resistencia--;
	if (t->Resistencia > 0) return false;
	t->Estado = EstadoTanque::Explotando;
	t->FrameExplosion = 0;
	return true;
}

void TanqueCln::ActualizarEfectos(Tanque^ t) {
	if (t->Enfriamiento > 0) t->Enfriamiento--;
	if (t->TicksEscudo > 0) t->TicksEscudo--;
	if (t->TicksVelocidad > 0) {
		t->TicksVelocidad--;
		if (t->TicksVelocidad == 0) t->Velocidad = t->VelocidadBase;
	}
	if (t->TicksDisparo > 0) {
		t->TicksDisparo--;
		if (t->TicksDisparo == 0) t->Capacidad = t->CapacidadBase;
	}
}

bool TanqueCln::AvanzarExplosion(Tanque^ t) {
	if (t->Estado != EstadoTanque::Explotando) return false;
	t->FrameExplosion++;
	return t->FrameExplosion >= Config::TicksExplosion * 3;
}
