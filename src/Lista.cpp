#include "Lista.h"

Lista::Lista(): _primer(NULL) , _ultimo(NULL)
{

}

void Lista::agregar(Elemento* elemento)
{
	if (elemento == NULL)
		return;

	elemento->setSiguiente(NULL);

	if (_primer == NULL)
		_primer = elemento;
	else
		_ultimo->setSiguiente(elemento);

	_ultimo = elemento;
}

bool Lista::eliminar(int indice)
{
	if (indice < 0)
		return false;

	Elemento* actual = _primer;
	Elemento* anterior = NULL;

	while (actual != NULL && indice > 0)
	{
		anterior = actual;
		actual = actual->getSiguiente();
		indice--;
	}

	if (actual == NULL)
		return false;

	if (anterior == NULL)
		_primer = actual->getSiguiente();
	else
		anterior->setSiguiente(actual->getSiguiente());

	if (actual == _ultimo)
		_ultimo = anterior;

	delete actual;

	return true;
}
