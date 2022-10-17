#ifndef LISTAS_HPP_INCLUDED
#define LISTAS_HPP_INCLUDED

template <typename T> struct Nodo {
	T dato; // valor que contiene el nodo
	Nodo<T>* sig; // puntero al siguiente nodo
};

template <typename T> void push(Nodo<T>* pila[], T valor)
{
	Nodo<T>* nuevo = new Nodo<T>;
	nuevo->dato = valor;
	nuevo->sig = pila[0];
	pila[0] = nuevo;
	if (pila[1]==nullptr)
		pila[1] = pila[0];
}

template <typename T> T pop(Nodo<T>* pila[])
{
	if (pila[0] == nullptr) {
		std::cout << "Error: pop en pila vacia" << std::endl;
		exit(EXIT_FAILURE);
		//modo no recomendado de terminar, en particular si uso objetos
	}
	T valor = pila[0]->dato;
	Nodo<T>* aux_elim1 = pila[0];
	pila[0] = pila[0]->sig;
	delete aux_elim1;
	if (pila[0]==nullptr) {
		Nodo<T>* aux_elim2 = pila[1];
		pila[1] = pila[0];
		delete aux_elim2;
	}
	return valor;
}

template <typename T> void agregar(Nodo<T> *cola[], T valor)
{
	Nodo<T> *nuevo = new Nodo<T>;
	nuevo->dato  = valor;
	nuevo ->sig = nullptr;

	if( cola[0] == nullptr )
	{
		cola[0] = nuevo;
		if( cola[1] == nullptr )
		{
			cola[1] = cola[0];
		}
	}
	else
	{
		Nodo<T> *aux = cola[0];
		while( aux->sig != nullptr )
		{
			aux = aux->sig;
		}
		aux->sig = nuevo;
		cola[2] = aux->sig;
	}
}

#endif // LISTAS_HPP_INCLUDED
