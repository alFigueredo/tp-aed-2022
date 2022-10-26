#include <iostream>
#include "listas.hpp"
using namespace std;

struct Pizza
{
	string gusto;
	int cant;
};

// ============ ENTEROS
int criterio_int(int a, int b)
{
	return a - b;
}

// ============ STRING
int criterio_str(string a, string b)
{
	return (a < b) ? -1 : (a > b);
}

// ============ Pizza buscando por GUSTO
int criterio_pizza(Pizza a, Pizza b)
{
	if (a.gusto == b.gusto)
		return 0;
	else
		return a.gusto > b.gusto ? 1 : -1;
}

ostream &operator<<(ostream &os, Pizza &p)
{
	os << p.gusto << " : " << p.cant;
	return os;
}

template <typename T> void mostrar(Lista<T>* lista, int orden=0)
{
	Nodo<T> *aux = orden==0 ? lista->cabeza : lista->cola;
	cout << "{ ";
	while (aux != nullptr)
	{
		cout << aux->dato;
		aux = aux->sig;
		if (aux != nullptr)
			cout << ", ";
	}
	cout << " }" << endl;
}

template <typename T> T* buscar_lineal(T clave, Lista<T>* lista, int (*criterio)(T, T))
{
    Nodo<T> *aux = lista->cabeza;
	while (aux != nullptr) {
		if (criterio(aux->dato, clave) == 0)
			return &aux->dato;
		aux = aux->sig;
	}
	return nullptr;
}

int main()
{
	Lista<int>* pila = new Lista <int>;
	push(pila, 1);
	push(pila, 2);
	push(pila, 3);
	cout << "Pila (1 2 3)" << endl;
	mostrar(pila);
	cout << endl << "Eliminamos" << endl;
	while (pila->cabeza != nullptr)
		cout << pop(pila) << endl;
	cout << endl << "Confirmamos que la pila esta vacía: " << endl;
	mostrar(pila);
	cout << "Se ha llegado al final de la pila mostrada" << endl;
	cout << "===================" << endl;
	Lista<string> *cola = new Lista <string>;
	string a = "uno", b = "dos", c = "tres";
	agregar(cola, a);
	agregar(cola, b);
	agregar(cola, c);
	cout << "Cola (uno dos tres)" << endl;
	mostrar(cola);
	cout << endl << "Eliminamos" << endl;
	while (cola->cabeza != nullptr)
		cout << pop(cola) << endl;
	cout << endl << "Confirmamos que la cola esta vacía: " << endl;
	mostrar(cola);
	cout << "Se ha llegado al final de la cola mostrada" << endl;
	cout << "===================" << endl;
	agregar(cola, "Juan"s);
	agregar(cola, "Pedro"s);
	agregar(cola, "Maria"s);
	cout << endl << "Los datos necesarios para la busqueda son: " << endl;
	mostrar(cola);
	string nombre;
	cout << endl << "Ingrese el nombre del item a buscar: ";
	while (cin >> nombre)
	{
		if (nombre == "break")
			break;
		if (buscar_lineal(nombre, cola, criterio_str) != nullptr)
			cout << nombre << " SI se encuentra en está lista" << endl;
		else
			cout << nombre << " NO se encuentra en está lista" << endl;
		cout << "Ingrese otro nombre a buscar: ";
	}
	cin.clear(); // como force EOF debo limpiar los bits de error
	cout << endl << "-----------------" << endl;
	Lista<Pizza> *lista = new Lista<Pizza>;
	agregar(lista, {"Muza", 4});
	agregar(lista, {"Fugazzeta", 1});
	agregar(lista, {"Especial", 3});
	agregar(lista, {"Pizzaiola", 2});
	cout << endl << "Los pedidos de la lista son: " << endl;
	mostrar(lista);
	Pizza pizzaClave;
	Pizza *ptrPizza;
	cout << endl << "Ingrese el gusto a buscar: ";
	while (cin >> pizzaClave.gusto)
	{
		if (pizzaClave.gusto == "break")
			break;
		ptrPizza = buscar_lineal(pizzaClave, lista, criterio_pizza);
		if (ptrPizza != nullptr)
			cout << "El gusto " << pizzaClave.gusto << " SI se encuentra en está lista ==> " << *ptrPizza << endl;
		else
			cout << "El gusto " << pizzaClave.gusto << " NO se encuentra en está lista " << endl;
		cout << "Ingrese nuevamente un nombre a buscar: ";
	}
	return EXIT_SUCCESS;
}

