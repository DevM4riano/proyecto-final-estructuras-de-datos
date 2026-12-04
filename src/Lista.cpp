#include "Lista.h"

Lista::Lista(): _primer(NULL) , _ultimo(NULL)
{

}

void Lista::agregar(Elemento* elemento)
{
	/*IMPLEMENTE ESTE METODO
		Dado un objeto de tipo puntero a Elemento agréguelo a la lista.

		Tenga pendiente que el atributo _primer guarda un puntero al primer elemento de la lista y que _ultimo es un puntero al al último elemento de la lista
	*/
	if (elemento == NULL) return;

	elemento->setSiguiente(NULL);
	if (_ultimo == NULL) _primer = elemento;
	else                 _ultimo->setSiguiente(elemento);
	_ultimo = elemento;
}

bool Lista::eliminar(int indice)
{
	/*
	IMPLEMENTE ESTE METODO
	Dado un indice entero elimine el objeto en esa posición.  Ejemplo si el parámetro indice es igual a 0 se eliminará el primer elemento.

	Esta función retorna un booleano,  retorno verdadero si el índice está contenido en la lista.

	Ejemplo, si la lista tiene 4 elementos y se pide eliminar el índice 9 este método retornará falso porque ese índice no está contenido en la lista.
	*/
	if (indice < 0 || _primer == NULL) return false;

	Elemento* p = _primer;

	if (indice == 0)
	{
		_primer = p->getSiguiente();
		if (_primer == NULL) _ultimo = NULL;
		delete p->getModelo();
		delete p;
		return true;
	}

	while (indice > 1 && p->getSiguiente() != NULL)
	{
		p = p->getSiguiente();
		--indice;
	}
	if (p->getSiguiente() == NULL) return false;

	Elemento* victima = p->getSiguiente();
	p->setSiguiente(victima->getSiguiente());
	if (victima == _ultimo) _ultimo = p;
	delete victima->getModelo();
	delete victima;
	return true;
}
