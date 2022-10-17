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

template <typename T>
void mostrar(Nodo<T> *lista[], int orden = 0)
{
	Nodo<T> *aux = lista[orden];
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

template <typename T>
T *buscar_lineal(T clave, Nodo<T> *lista[2], int (*criterio)(T, T))
{
	Nodo<T> *aux = lista[0];
	while (aux != nullptr)
	{
		if (criterio(aux->dato, clave) == 0)
			return &aux->dato;
		aux = aux->sig;
	}
	return nullptr;
}

int main()
{
	Nodo<int> *pila[2]{};
	push(pila, 1);
	push(pila, 2);
	push(pila, 3);
	cout << "Pila (1 2 3)" << endl;
	mostrar(pila);
	cout << endl << "Eliminamos" << endl;
	while (pila[0] != nullptr)
		cout << pop(pila) << endl;
	cout << endl << "Confirmamos pila vacía:" << endl;
	mostrar(pila);
	cout << "fin mostrar pila" << endl;
	cout << "-----------------" << endl;
	Nodo<string> *cola[2]{};
	string a = "uno", b = "dos", c = "tres";
	agregar(cola, a);
	agregar(cola, b);
	agregar(cola, c);
	cout << "Cola (uno dos tres)" << endl;
	mostrar(cola);
	cout << endl << "Eliminamos" << endl;
	while (cola[0] != nullptr)
		cout << pop(cola) << endl;
	cout << endl << "Confirmamos cola vacía:" << endl;
	mostrar(cola);
	cout << "fin mostrar cola" << endl;
	cout << "-----------------" << endl;
	string nombre1 = "Juan", nombre2 = "Pedro", nombre3 = "Maria";
	agregar(cola, nombre1);
	agregar(cola, nombre2);
	agregar(cola, nombre3);
	cout << endl << "Datos para la búsqueda" << endl;
	mostrar(cola);
	string nombre;
	cout << endl << "Ingrese el nombre a buscar: ";
	while (cin >> nombre)
	{
		if (nombre == "break")
			break;
		if (buscar_lineal(nombre, cola, criterio_str) != nullptr)
			cout << nombre << " SI está en la lista" << endl;
		else
			cout << nombre << " NO está en la lista" << endl;
		cout << "Ingrese el nombre a buscar: ";
	}
	cin.clear(); // como force EOF debo limpiar los bits de error
	cout << endl << "-----------------" << endl;
	Nodo<Pizza> *lista[2]{};
	agregar(lista, {"Muza", 4});
	agregar(lista, {"Fugazzeta", 1});
	agregar(lista, {"Especial", 3});
	agregar(lista, {"Pizzaiola", 2});
	cout << endl << "Pedidos en la lista:" << endl;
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
			cout << pizzaClave.gusto << " SI está en la lista ==> " << *ptrPizza << endl;
		else
			cout << pizzaClave.gusto << " NO está en la lista" << endl;
		cout << "Ingrese el nombre a buscar: ";
	}
	return EXIT_SUCCESS;
}
