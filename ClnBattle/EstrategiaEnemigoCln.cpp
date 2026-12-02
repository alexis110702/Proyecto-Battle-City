#include "EstrategiaEnemigoCln.h"
#include "AzarCln.h"

using namespace System;
using namespace CadBattle;
using namespace ClnBattle;

// ---------------------------------------------------------------------
//  Funciones de apoyo compartidas por las estrategias
// ---------------------------------------------------------------------

/// Direccion que acerca al tanque al punto (tx, ty), priorizando el eje con mayor distancia
static Direccion DireccionHacia(Enemigo^ e, int tx, int ty) {
	int dx = tx - e->X;
	int dy = ty - e->Y;
	if (Math::Abs(dx) > Math::Abs(dy)) return dx < 0 ? Direccion::Izquierda : Direccion::Derecha;
	return dy < 0 ? Direccion::Arriba : Direccion::Abajo;
}

/// true si el objetivo esta en la misma fila o columna y el tanque lo esta mirando
static bool Apunta(Enemigo^ e, Entidad^ objetivo) {
	if (objetivo == nullptr || !objetivo->Activo) return false;
	int margen = Config::Celda / 2;
	int cx = e->X + e->Ancho / 2, cy = e->Y + e->Alto / 2;
	int ox = objetivo->X + objetivo->Ancho / 2, oy = objetivo->Y + objetivo->Alto / 2;
	if (Math::Abs(cx - ox) < margen) {
		if (e->Dir == Direccion::Abajo && oy > cy) return true;
		if (e->Dir == Direccion::Arriba && oy < cy) return true;
	}
	if (Math::Abs(cy - oy) < margen) {
		if (e->Dir == Direccion::Derecha && ox > cx) return true;
		if (e->Dir == Direccion::Izquierda && ox < cx) return true;
	}
	return false;
}

static Direccion DireccionAlAzar() {
	return static_cast<Direccion>(AzarCln::Instancia->Entre(0, 4));
}

// ---------------------------------------------------------------------
//  Patrulla (tanque basico)
// ---------------------------------------------------------------------
Direccion EstrategiaPatrulla::ElegirDireccion(Mapa^ mapa, Enemigo^ e) {
	int r = AzarCln::Instancia->Entre(0, 100);
	if (r < 35) return Direccion::Abajo;
	if (r < 55 && mapa->Base != nullptr) {
		if (mapa->Base->X < e->X) return Direccion::Izquierda;
		if (mapa->Base->X > e->X) return Direccion::Derecha;
		return Direccion::Abajo;
	}
	return DireccionAlAzar();
}

bool EstrategiaPatrulla::DebeDisparar(Mapa^ mapa, Enemigo^ e) {
	return AzarCln::Instancia->Probabilidad(3);
}

// ---------------------------------------------------------------------
//  Cazador (tanque rapido)
// ---------------------------------------------------------------------
Direccion EstrategiaCazador::ElegirDireccion(Mapa^ mapa, Enemigo^ e) {
	Jugador^ j = mapa->TanqueJugador;
	if (j != nullptr && j->Estado == EstadoTanque::Vivo && AzarCln::Instancia->Probabilidad(60))
		return DireccionHacia(e, j->X, j->Y);
	return DireccionAlAzar();
}

bool EstrategiaCazador::DebeDisparar(Mapa^ mapa, Enemigo^ e) {
	Jugador^ j = mapa->TanqueJugador;
	if (j != nullptr && j->Estado == EstadoTanque::Vivo && Apunta(e, j))
		return AzarCln::Instancia->Probabilidad(40);
	return AzarCln::Instancia->Probabilidad(2);
}

// ---------------------------------------------------------------------
//  Asedio (tanque pesado)
// ---------------------------------------------------------------------
Direccion EstrategiaAsedio::ElegirDireccion(Mapa^ mapa, Enemigo^ e) {
	if (mapa->Base != nullptr && AzarCln::Instancia->Probabilidad(65))
		return DireccionHacia(e, mapa->Base->X, mapa->Base->Y);
	return DireccionAlAzar();
}

bool EstrategiaAsedio::DebeDisparar(Mapa^ mapa, Enemigo^ e) {
	if (Apunta(e, mapa->Base)) return AzarCln::Instancia->Probabilidad(30);
	return AzarCln::Instancia->Probabilidad(4);
}
