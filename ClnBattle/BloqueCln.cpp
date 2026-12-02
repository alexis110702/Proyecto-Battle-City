#include "BloqueCln.h"

using namespace CadBattle;
using namespace ClnBattle;

bool BloqueCln::EsSolido(Bloque^ b) {
	if (!b->Activo) return false;
	return b->Tipo == TipoBloque::Ladrillo || b->Tipo == TipoBloque::Acero
		|| b->Tipo == TipoBloque::Agua || b->Tipo == TipoBloque::Base;
}

bool BloqueCln::DetieneProyectil(Bloque^ b) {
	if (!b->Activo) return false;
	return b->Tipo == TipoBloque::Ladrillo || b->Tipo == TipoBloque::Acero || b->Tipo == TipoBloque::Base;
}

void BloqueCln::RecibirImpacto(Bloque^ b, bool deJugador) {
	if (b->Tipo == TipoBloque::Ladrillo) {
		// obstaculo destructible
		b->Resistencia--;
		if (b->Resistencia <= 0) b->Activo = false;
	}
	else if (b->Tipo == TipoBloque::Base) {
		// solo la destruye un proyectil enemigo
		if (!deJugador) {
			b->Resistencia = 0;
			b->Activo = false;
		}
	}
	// El acero es indestructible y el agua / arbusto no reciben impactos
}
