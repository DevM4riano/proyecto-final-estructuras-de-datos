#include "Lista.h"

Lista::Lista(): _primer(NULL) , _ultimo(NULL)
{

}

void Lista::agregar(Elemento* elemento)
{
	if (elemento == NULL)
		return;

	// El nuevo elemento siempre queda al final de la lista.
	elemento->setSiguiente(NULL);

	if (_primer == NULL)
	{
		// Lista vacia: el nuevo elemento es primero y ultimo.
		_primer = elemento;
		_ultimo = elemento;
	}
	else
	{
		// Se enlaza despues del ultimo y se actualiza la cola.
		_ultimo->setSiguiente(elemento);
		_ultimo = elemento;
	}
}

bool Lista::eliminar(int indice)
{
	if (_primer == NULL || indice < 0)
		return false;

	Elemento* actual = _primer;
	Elemento* anterior = NULL;
	int posicion = 0;

	// Recorrer la lista hasta el nodo en la posicion solicitada.
	while (actual != NULL && posicion < indice)
	{
		anterior = actual;
		actual = actual->getSiguiente();
		posicion++;
	}

	// El indice no existe dentro de la lista.
	if (actual == NULL)
		return false;

	// Desenlazar el nodo segun sea la cabeza o un nodo intermedio/final.
	if (anterior == NULL)
		_primer = actual->getSiguiente();
	else
		anterior->setSiguiente(actual->getSiguiente());

	// Si el nodo eliminado era el ultimo, el anterior pasa a ser la cola.
	if (actual == _ultimo)
		_ultimo = anterior;

	// Liberar el nodo eliminado.
	delete actual;

	return true;
}
