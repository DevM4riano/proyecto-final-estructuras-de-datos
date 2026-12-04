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
		_primer = elemento;              // lista vacia: es primero y ultimo
	else
		_ultimo->setSiguiente(elemento); // se enlaza despues del ultimo

	_ultimo = elemento;
}

bool Lista::eliminar(int indice)
{
	if (indice < 0)
		return false;

	// Solo dos punteros: 'anterior' va un paso atras de 'actual'.
	Elemento* actual = _primer;
	Elemento* anterior = NULL;

	// Se reutiliza 'indice' como contador: avanza hasta la posicion pedida.
	while (actual != NULL && indice > 0)
	{
		anterior = actual;
		actual = actual->getSiguiente();
		indice--;
	}

	// El indice no existe dentro de la lista.
	if (actual == NULL)
		return false;

	// Desenlazar segun sea la cabeza o un nodo intermedio/final.
	if (anterior == NULL)
		_primer = actual->getSiguiente();
	else
		anterior->setSiguiente(actual->getSiguiente());

	// Si se elimino el ultimo, 'anterior' pasa a ser la nueva cola.
	if (actual == _ultimo)
		_ultimo = anterior;

	delete actual;

	return true;
}
