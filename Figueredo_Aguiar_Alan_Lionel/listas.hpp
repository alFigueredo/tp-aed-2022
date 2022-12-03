#ifndef LISTAS_HPP_INCLUDED
#define LISTAS_HPP_INCLUDED
using namespace std;

template <typename T> struct Nodo {
	T dato; // valor que contiene el nodo
	Nodo<T>* ant; // puntero al nodo anterior
	Nodo<T>* sig; // puntero al siguiente nodo
};

template <typename T> struct Lista {
	Nodo<T>* cabeza=nullptr;
	Nodo<T>* cola=nullptr;
};

template <typename T> void push(Lista<T>* &pila, T valor)
{
	Nodo<T> *nuevo = new Nodo<T>;
	nuevo->dato = valor;
	nuevo->ant = nullptr;
	nuevo->sig = pila->cabeza;
	if (pila->cabeza)
		pila->cabeza->ant = nuevo;
	pila->cabeza = nuevo;
	if (pila->cola==nullptr)
		pila->cola = pila->cabeza;
}

template <typename T> T pop(Lista<T>* &pila)
{
	if (pila->cabeza == nullptr) {
		cout << "Error: pop en pila vacia" << endl;
		exit(EXIT_FAILURE);
		// modo no recomendado de terminar, en particular si uso objetos
	}
	T valor = pila->cabeza->dato;
	Nodo<T>* aux_elim1 = pila->cabeza;
	pila->cabeza = pila->cabeza->sig;
	delete aux_elim1;
	if (pila->cabeza==nullptr) {
		Nodo<T>* aux_elim2 = pila->cola;
		pila->cola = pila->cabeza;
		delete aux_elim2;
	}
	return valor;
}

template <typename T> void agregar(Lista<T>*& lista, T valor)
{
	Nodo<T> *nuevo = new Nodo<T>;
	nuevo->dato = valor;
	nuevo->sig = nullptr;
	if (lista->cabeza == nullptr)
	{
		nuevo->ant = nullptr;
		lista->cabeza = nuevo;
		lista->cola = lista->cabeza;
	}
	else
	{
		nuevo->ant = lista->cola;
		lista->cola->sig = nuevo;
		lista->cola = lista->cola->sig;
	}
}

#endif // LISTAS_HPP_INCLUDED
