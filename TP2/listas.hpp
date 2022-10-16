#ifndef LISTAS_HPP_INCLUDED
#define LISTAS_HPP_INCLUDED

using namespace std;

template <typename T> struct Nodo {
	T dato; // valor que contiene el nodo
	Nodo<T>* sig; // puntero al siguiente nodo
};

template <typename T> struct Lista {
	Nodo<T>* cabeza=nullptr;
	Nodo<T>* cola=nullptr;
};

template <typename T> void push(Lista<T>* &pila, T valor)
{
	Nodo<T>* nuevo = new Nodo<T>;
	nuevo->dato = valor;
	nuevo->sig = pila->cabeza;
	pila->cabeza = nuevo;
	if (pila->cola==nullptr)
		pila->cola = pila->cabeza;
}

template <typename T> T pop(Lista<T>* &pila)
{
	if (pila->cabeza == nullptr) {
		cout << "Error: pop en pila vacia" << endl;
		exit(EXIT_FAILURE);
		//modo no recomendado de terminar, en particular si uso objetos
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

template <typename T> void agregar(Nodo<T>*& cola, T valor)
{
	Nodo<T>* nuevo = new Nodo<T>;
	nuevo->dato = valor;
	nuevo->sig = nullptr;
	if (cola == nullptr) {
		cola = nuevo;
	} else {
		Nodo<T>* aux = cola;
		while (aux->sig != nullptr) //mientras que no sea el último
			aux = aux->sig;  //avanzo al siguiente
		aux->sig = nuevo;
	}
}

#endif // LISTAS_HPP_INCLUDED
