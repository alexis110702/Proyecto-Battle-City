#include "AzarCln.h"

using namespace System;
using namespace ClnBattle;

AzarCln::AzarCln() {
	aleatorio = gcnew Random();
}

int AzarCln::Entre(int minimo, int maximo) {
	return aleatorio->Next(minimo, maximo);
}

bool AzarCln::Probabilidad(int porcentaje) {
	return aleatorio->Next(0, 100) < porcentaje;
}
