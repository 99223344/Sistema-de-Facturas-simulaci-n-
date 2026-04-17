#include <iostream>
#include <list>
#include <string>
#include <cstdlib>//usar el "cls"
#include <algorithm> //usar el transform
using namespace std;

string cate[] = { "FRESCOS","DESPENSA","LACTEOS","BEBIDAS","CONGELADOS","LIMPIEZA","CUIDADO PERSONAL","MASCOTAS","TECNOLOGIA" };

struct Cliente {
    int id_Cliente = 0;
    string nombre, correo, rfc, telefono;
    list<int> lista_facturas;
    
};
struct Producto {
    int id_Producto=0;
    string nombre;
    float precio=0;
    int categoria=0,stock=0;
};

struct List_Productos {
    int id_pro = 0, cantidad = 0;
};

struct Factura {
    int dia = 0, mes = 0, anio = 0;
    int id_Factura = 0, id_Cliente=0;
    float  iva = 0.16, total = 0;
    list<List_Productos> lista_Productos;
};


//Funciones para el cliente.............................................
void Registrar_clientes(list<Cliente>& Clientes);
void Buscar_clientes(list<Cliente>& Clientes);
void Modificar_datos(list<Cliente>& Clientes);
void Listar_todos_clientes(list<Cliente>& Clientes);
void Muestra_general(const Cliente& C);
void Lista_Rapida(list<Cliente>& Clientes);

//Funciones de gestion de productos.....................................
void Registrar_productos(list<Producto>& Productos);
void Buscar_productos(list<Producto>& Productos);
void Modificar_productos(list<Producto>& Productos);
void Listar_productos(list<Producto>& Productos);
void Muestra_general_Productos(const Producto& C);
void Muestra_rapida_productos(list<Producto>& Productos);

//Funciones de Facturacion..............................................
void Crear_facturas_seleccionando_cliente(list<Cliente>& Clientes, list<Producto>& Productos, list<Factura>& Facturas);
void Crear_Factura(list<Factura>& Facturas, int id_del_cliente, list<Producto>& Productos);
float Verfificador_Precio(list<Producto>& Productos, int id_produc);
void Mostrar_historial_facturas(list<Factura>& Facturas, list<Cliente>& Clientes, list<Producto>& Productos);
void mostrar_lista_facturas(list<Factura>& Facturas, int ID, list<Producto>& Productos);
void mostrar_lista_productos(list<Producto>& Productos, int ID, int cant);

//Funciones para sub menus..............................................
void Menu_Clientes(list<Cliente>& Clientes);
void Menu_Productos(list<Producto>& Productos);
void Menu_Facturas(list<Cliente>& Clientes, list<Producto>& Productos, list<Factura>& Facturas);


//Funciones del sistema.................................................
int Verificar_numero();
float Verificar_numero_float();
void Pausa();
int Verificar_Rango(int a, int b);


//Sobre carga de funciones para generar ID..............................
int id_Generador(const list<Cliente>& Clientes);
int id_Generador(const list<Producto>& Productos);
int id_Generador(const list<Factura>& Facturas);

int main()
{
    list<Cliente> Clientes;
    list<Producto> Productos;
    list<Factura> Facturas;
    int x = 0;
    do {
        system("cls");
        cout << "////////////////////////////////// Menu del sistema //////////////////////////////////" << endl << endl;
        cout << "Clientes.............................1" << endl;
        cout << "Facturas.............................2" << endl;
        cout << "Productos............................3" << endl;
        cout << "Salir................................4" << endl;
        cout << endl << "Ingrese una opcion: ";
        x = Verificar_Rango(1, 4);
        system("cls");
        switch (x) {
        case 1:
            Menu_Clientes(Clientes);
            break;
        case 2:
            Menu_Facturas(Clientes, Productos, Facturas);
            break;
        case 3:
            Menu_Productos(Productos);
            break;
        }
        system("cls");
    } while (x != 4);

    return 0;
}

//Funciones para sub menus---------------------------------------------------------------------------------------------------
void Menu_Clientes(list<Cliente>& Clientes) {
    int x = 0;
    do {
        system("cls");
        cout << "////////////////////////////////// Menu de Clientes //////////////////////////////////" << endl << endl;
        cout << "Registrar Cliente....................1" << endl;
        cout << "Buscar Cliente.......................2" << endl;
        cout << "Modificar Datos de un Cliente........3" << endl;
        cout << "Listas de Clientes...................4" << endl;
        cout << "Regresar.............................5" << endl;
        cout << endl << "Ingrese una opcion: ";
        x = Verificar_Rango(1, 5);
        system("cls");
        switch (x) {
        case 1:
            Registrar_clientes(Clientes);
            break;
        case 2:
            Buscar_clientes(Clientes);
            break;
        case 3:
            Modificar_datos(Clientes);
            break;
        case 4:
            Listar_todos_clientes(Clientes);
            break;
        }
        system("cls");
    } while (x != 5);
}

void Menu_Productos(list<Producto>& Productos) {
    int x = 0;
    do {
        system("cls");
        cout << "////////////////////////////////// Menu de Productos //////////////////////////////////" << endl << endl;
        cout << "Registrar Producto....................1" << endl;
        cout << "Buscar Producto.......................2" << endl;
        cout << "Modificar Datos de un Producto........3" << endl;
        cout << "Listas de Productos...................4" << endl;
        cout << "Regresar..............................5" << endl;
        cout << endl << "Ingrese una opcion: ";
        x = Verificar_Rango(1, 5);
        system("cls");
        switch (x) {
        case 1:
            Registrar_productos(Productos);
            break;
        case 2:
            Buscar_productos(Productos);
            break;
        case 3:
            Modificar_productos(Productos);
            break;
        case 4:
            Listar_productos(Productos);
            break;
        }
        system("cls");
    } while (x != 5);

}

void Menu_Facturas(list<Cliente>& Clientes, list<Producto>& Productos, list<Factura>& Facturas) {
    int x = 0;
    if (Clientes.empty() || Productos.empty() ){
        if (Clientes.empty()) {
            cout << "Lista de clientes vacia..." << endl;
        }
        if (Productos.empty()) {
            cout << "Lista de productos vacia..." << endl;
        }
        Pausa();
        return;
    }
    do {
        system("cls");
        cout << "////////////////////////////////// Menu de Facturacion //////////////////////////////////" << endl << endl;
        cout << "Crear Factura ............................1" << endl;
        cout << "Mostrar facturas del cliente..............2" << endl;
        cout << "Regresar..................................5" << endl;
        cout << endl << "Ingrese una opcion: ";
        x = Verificar_Rango(1, 5);
        system("cls");
        switch (x) {
        case 1:
            Crear_facturas_seleccionando_cliente(Clientes,Productos, Facturas);
            break;
        case 2:
            
            break;
        case 3:
            
            break;
        case 4:
            
            break;
        }
        system("cls");
    } while (x != 5);
}

//Funciones de facturas-----------------------------------------------------------------------------------------------------
void Crear_facturas_seleccionando_cliente(list<Cliente>& Clientes, list<Producto>& Productos, list<Factura>& Facturas) {
    int z = 0;
    int id_G = 0;
    cout << "////////////////////////////////// Generacion de Facturas //////////////////////////////////" << endl << endl;
    cout << "Seleccion del cliente (id)... Desea desplegar la lista rapida de clientes? SI=1 NO=0: ";
    z = Verificar_Rango(0, 1);
    if (z == 1) {
        Lista_Rapida(Clientes);
    }
    cout << endl << endl;
    cout << "Ingrese el Id del cliente: ";
    id_G = Verificar_numero();
    for (auto& it : Clientes) {
        if (it.id_Cliente == id_G) {
            Crear_Factura(Facturas, it.id_Cliente, Productos);
        }
    }
}

void Crear_Factura(list<Factura>& Facturas, int id_del_cliente, list<Producto>& Productos) {
    Factura aux;
    List_Productos aux_pro;

    int maxID_Produc = Productos.back().id_Producto;
    int iterador = 0,id_lista_productos=0;
    cout << "------------- Creacion de Factura -------------" << endl << endl;
    aux.id_Factura = id_Generador(Facturas);
    aux.id_Cliente = id_del_cliente;
    cout << "Ingresar dia: ";
    aux.dia = Verificar_Rango(1, 31);
    cout << "Ingresar Mes: ";
    aux.mes = Verificar_Rango(1, 12);
    cout << "Ingresar Año: "; 
    aux.anio = Verificar_numero();
    cout << endl;
    cout << "Lista de productos que desea agregar a la factura..." << endl;
    Muestra_rapida_productos(Productos);
    cout << endl;
    do {
        cout << "Ingrese el Id del producto: ";
        aux_pro.id_pro = Verificar_Rango(1,maxID_Produc);
        cout << "Ingrese el numero de unidades: ";
        aux_pro.cantidad = Verificar_numero();
        aux.lista_Productos.push_back(aux_pro);
        cout << endl << "Producto ingresado...." << endl;
        cout << "¿Desea ingresar otro producto? SI=1 NO=0: ";
        iterador = Verificar_Rango(0, 1);
        cout << endl;
    }while (iterador == 1);
    
    float subtotal = 0;
    for (auto& i : aux.lista_Productos) {
        float precio = Verfificador_Precio(Productos, i.id_pro);
        subtotal += precio * i.cantidad;
    }
    aux.total = subtotal + (subtotal * aux.iva);

    Facturas.push_back(aux);

    cout << endl << endl << "Factura Creada..." << endl;
    Pausa();
}

float Verfificador_Precio(list<Producto>& Productos, int id_produc) {
    for (auto& it : Productos) {
        if (id_produc == it.id_Producto) {
            return it.precio;
        }
    }
}

void Mostrar_historial_facturas(list<Factura>& Facturas,list<Cliente>& Clientes, list<Producto>& Productos) {
    cout << "------------- Listas de las Facturas por Cliente -------------" << endl << endl;
    for (auto& it : Clientes) {
        cout << "ID: " << it.id_Cliente << endl;
        cout << "Nombre: " << it.nombre << endl;
        cout << "ID: " << it.rfc << endl;
        cout << "ID: " << it.telefono << endl;
        cout << "ID: " << it.correo << endl;
        for (auto& x : it.lista_facturas) {
            mostrar_lista_facturas(Facturas, x,Productos);
        }
    }
}

void mostrar_lista_facturas(list<Factura>& Facturas, int ID, list<Producto>& Productos) {
    for (auto& it : Facturas) {
        if (it.id_Factura == ID) {
            cout <<"Fecha: " << it.dia << "/" << it.mes << "/" << it.anio << endl;
            cout <<"Id: " << it.id_Factura << endl;
            cout << "-------------------------------" << endl;
            for (auto& x : it.lista_Productos) {
                mostrar_lista_productos(Productos, x.id_pro, x.cantidad);
            }
            cout << "Total: " << it.total;
        }
    }
}

void mostrar_lista_productos(list<Producto>& Productos, int ID, int cant) {
    for (auto& it : Productos) {
        if (it.id_Producto== ID) {
            cout << "ID: " << it.id_Producto << endl;
            cout << " " << it.nombre << "..... " << cant << endl;

        }
    }
}

//Funciones del cliente------------------------------------------------------------------------------------------------------

void Registrar_clientes(list<Cliente>& Clientes){
    Cliente aux;
    int x = 0;
    do {
        cout << "////////////////////////////////// Registro de Clientes //////////////////////////////////" << endl << endl;
        cout << "Ingrese nombre: ";
        getline(cin, aux.nombre);
        transform(aux.nombre.begin(), aux.nombre.end(), aux.nombre.begin(), ::toupper);
        cout << "------------------------------------------------------------------------------------------" << endl;
        cout << "Ingrese corre: ";
        getline(cin, aux.correo);
        transform(aux.correo.begin(), aux.correo.end(), aux.correo.begin(), ::toupper);
        cout << "-------------------------------------------------------------------------------------------" << endl;
        cout << "Ingrese RFC: ";
        getline(cin, aux.rfc);
        transform(aux.rfc.begin(), aux.rfc.end(), aux.rfc.begin(), ::toupper);
        cout << "--------------------------------------------------------------------------------------------" << endl;
        cout << "Ingrese numero de tel: ";
        getline(cin, aux.telefono);
        transform(aux.telefono.begin(), aux.telefono.end(), aux.telefono.begin(), ::toupper);
        cout << "--------------------------------------------------------------------------------------------" << endl<<endl;

        aux.id_Cliente = id_Generador(Clientes);

        Clientes.push_back(aux);
        cout << "Cliente ingresado... " << endl;
        
        cout << "Ingresar otro Cliente: SI=1 , NO= 0: ";
        x = Verificar_Rango(0, 1);
        system("cls");
    } while (x == 1);
}

void Buscar_clientes(list<Cliente>& Clientes) {
    string Nombre;
    int x=0;
    bool encontrado = false;
    cout << "////////////////////////////////// Busqueda de Cliente //////////////////////////////////" << endl << endl;
    if (Clientes.empty()) {
        cout << "La lista esta vacia..." << endl;;
        Pausa();
        return;
    }
    system("cls");
    do {
        cout << "////////////////////////////////// Busqueda de Cliente //////////////////////////////////" << endl << endl;
        cout << "Ingrese nombre del Ciente: ";
        getline(cin, Nombre);
        transform(Nombre.begin(), Nombre.end(), Nombre.begin(), ::toupper);
        for (auto& it : Clientes) {
            if (it.nombre == Nombre) {
                cout << "--------------------------------------------------------------------------------------------" << endl;
                cout << "Id: " << it.id_Cliente << endl;
                cout << "Nombre: " << it.nombre << endl;
                cout << "Correo: " << it.correo << endl;
                cout << "RFC: " << it.rfc << endl;
                cout << "Telefono: " << it.telefono << endl;
                cout << "---------------------------------------------------------------------------------------------" << endl;
                encontrado = true;
            }
        }
        if (encontrado == false) {
            cout << "Cliente no encontrado...." << endl;
        }

        cout << "Desea volver a buscar?...(SI=1,NO=0): ";
        x = Verificar_Rango(0, 1);
        system("cls");
        encontrado = false;
    } while (x == 1);
}
void Modificar_datos(list<Cliente>& Clientes) {
    cout << "////////////////////////////////// Modificar datos del Cliente //////////////////////////////////" << endl << endl;
    int x = 0;
    string Nombre;
    if (Clientes.empty()) {
        cout << "La lista esta vacia..." << endl;;
        Pausa();
        return;
    }
    
    
    cout << "Ingrese nombre del Ciente: ";
    getline(cin, Nombre);
    transform(Nombre.begin(), Nombre.end(), Nombre.begin(), ::toupper);
    for (auto& it : Clientes) {
        if (it.nombre == Nombre) {
        
            do {
                system("cls");
                cout << "////////////////////////////////// Modificar datos del Cliente //////////////////////////////////" << endl << endl;
                Muestra_general(it);
                cout << "Modificar Nombre.........1" << endl;
                cout << "Modificar Correo.........2" << endl;
                cout << "Modificar RFC............3" << endl;
                cout << "Modificar Telefono.......4" << endl;
                cout << "Finalizar................5" << endl;
                cout << endl << "Ingrese la opcion: ";
                x = Verificar_Rango(1, 5);
                switch (x) {
                case 1:
                    cout << "Nombre: ";
                    getline(cin, it.nombre);
                    transform(it.nombre.begin(), it.nombre.end(), it.nombre.begin(), ::toupper);
                    break;
                case 2:
                    cout << "Correo: ";
                    getline(cin, it.correo);
                    transform(it.correo.begin(), it.correo.end(), it.correo.begin(), ::toupper);
                    break;
                case 3:
                    cout << "RFC: ";
                    getline(cin, it.rfc);
                    transform(it.rfc.begin(), it.rfc.end(), it.rfc.begin(), ::toupper);
                    break;
                case 4:
                    cout << "Telefono: ";
                    getline(cin, it.telefono);
                    transform(it.telefono.begin(), it.telefono.end(), it.telefono.begin(), ::toupper);
                    break;
                }
                if (x != 5) {
                    cout << endl << "+++++++++++++++++++++ Datos Actualizados +++++++++++++++++++++" << endl;
                    Muestra_general(it);

                    Pausa();
                }
            } while (x != 5);
            return;
        } 
    }
    cout << "Cliente no encontrado..." << endl;
    Pausa();
    system("cls");
}

void Listar_todos_clientes(list<Cliente>& Clientes) {
    cout << "////////////////////////////////// Lista de Clientes //////////////////////////////////" << endl << endl;
    if (Clientes.empty()) {
        cout << "La lista esta vacia..." << endl;;
        Pausa();
        return;
    }
    for (auto& it : Clientes) {
        cout << "----------------------------------------------------------------------------------------------" << endl;
        cout << "Id: " << it.id_Cliente << endl;
        cout << "Nombre: " << it.nombre << endl;
        cout << "Correo: " << it.correo << endl;
        cout << "RFC: " << it.rfc << endl;
        cout << "Telefono: " << it.telefono << endl;
        cout << "----------------------------------------------------------------------------------------------" << endl;
    }
    Pausa();
}

void Muestra_general(const Cliente& C) {
    cout << "----------------------------------------------------------------------------------------------------" << endl;
    cout << "Id: " << C.id_Cliente << endl;
    cout << "Nombre: " << C.nombre << endl;
    cout << "Correo: " << C.correo << endl;
    cout << "RFC: " << C.rfc << endl;
    cout << "Telefono: " << C.telefono << endl;
    cout << "----------------------------------------------------------------------------------------------------" << endl;
}

void Lista_Rapida(list<Cliente>& Clientes) {
    for (auto& it : Clientes) {
        cout << "Id: " << it.id_Cliente << " | " << "Nombre: " << it.nombre << endl;
    }
}

//Funciones de productos-------------------------------------------------------------------------------------------------------------------------

void Registrar_productos(list<Producto>& Productos) {
    Producto aux;
    int x = 0;
    do {
        cout << "////////////////////////////////// Registro de Productos //////////////////////////////////" << endl << endl;
        cout << "Ingrese nombre del producto: ";
        getline(cin, aux.nombre);
        transform(aux.nombre.begin(), aux.nombre.end(), aux.nombre.begin(), ::toupper);
        cout << "---------------------------------------------------------------------------------------------------" << endl;
        cout << "Ingrese el precio: ";
        aux.precio = Verificar_numero_float();
        cout << "---------------------------------------------------------------------------------------------------" << endl;
        cout << "Seleccione categoria: FRESCOS=1, DESPENSA=2, LACTEOS=3, BEBIDAS=4, CONGELADOS=5, LIMPIEZA=6, CUIDADO PERSONAL=7, MASCOTAS=8, TECNOLOGIA=9 ";
        aux.categoria = Verificar_Rango(1,9);
        cout << "---------------------------------------------------------------------------------------------------" << endl;
        cout << "Ingrese el stock: ";
        aux.stock = Verificar_numero();
        cout << "---------------------------------------------------------------------------------------------------" << endl;
        aux.id_Producto = id_Generador(Productos);
        Productos.push_back(aux);
        cout << endl << "Producto ingresado.... " << endl<<endl;
        cout << "¿Desea ingresar otro? SI=1 , NO=0: ";
        x = Verificar_Rango(0, 1);
        system("cls");
    } while (x==1);

}
void Buscar_productos(list<Producto>& Productos) {
    bool encontrado = false;
    string no;
    int x = 0;
    cout << "////////////////////////////////// Busqueda de Producto //////////////////////////////////" << endl << endl;
    if (Productos.empty()) {
        cout << "La lista esta vacia..." << endl;;
        Pausa();
        return;
    }
    system("cls");
    do {
        cout << "////////////////////////////////// Busqueda de Producto //////////////////////////////////" << endl << endl;
        cout << "Ingrese nombre del producto: ";
        getline(cin,no);
        transform(no.begin(), no.end(), no.begin(), ::toupper);

        for (auto& it : Productos) {
            if (it.nombre == no) {
                cout << endl << "---------------------------------------------------------";
                cout << "ID: " << it.id_Producto << endl;
                cout << "Nombre: " << it.nombre << endl;
                cout << "Precio: " << it.precio << endl;
                cout << "Categoria: " << cate[it.categoria - 1]<<endl;
                cout << "Stock: " << it.stock << endl;
                cout << "---------------------------------------------------------" << endl;
                encontrado = true;
            }
        }

        if (encontrado == false) {
            cout << "Producto no encontrado......"<<endl;
        }

        cout << "Desea volver a buscar: SI=1 , NO=0: ";
        x = Verificar_Rango(0, 1);
        encontrado = false;
        system("cls");
    } while (x==1);

}

void Modificar_productos(list<Producto>& Productos) {
    cout << "////////////////////////////////// Modificar datos de Productos //////////////////////////////////" << endl << endl;
    int x = 0;
    string Nombre;
    if (Productos.empty()) {
        cout << "La lista esta vacia..." << endl;;
        Pausa();
        return;
    }


    cout << "Ingrese nombre del Ciente: ";
    getline(cin, Nombre);
    transform(Nombre.begin(), Nombre.end(), Nombre.begin(), ::toupper);
    for (auto& it : Productos) {
        if (it.nombre == Nombre) {

            do {
                system("cls");
                cout << "////////////////////////////////// Modificar datos de Productos //////////////////////////////////" << endl << endl;
                Muestra_general_Productos(it);
                cout << "Modificar Nombre.......1" << endl;
                cout << "Modificar Categoria....2" << endl;
                cout << "Modificar Precio.......3" << endl;
                cout << "Modificar Stock........4" << endl;
                cout << "Finalizar..............5" << endl;
                cout << endl << "Ingrese la opcion: ";
                x = Verificar_Rango(1, 5);
                switch (x) {
                case 1:
                    cout << "Nombre: ";
                    getline(cin, it.nombre);
                    transform(it.nombre.begin(), it.nombre.end(), it.nombre.begin(), ::toupper);
                    break;
                case 2:
                    cout << "Seleccione categoria: FRESCOS=1, DESPENSA=2, LACTEOS=3, BEBIDAS=4, CONGELADOS=5, LIMPIEZA=6, CUIDADO PERSONAL=7, MASCOTAS=8, TECNOLOGIA=9 : ";
                    it.categoria = Verificar_Rango(1, 9);
                    break;
                case 3:
                    cout << "Precio: ";
                    it.precio = Verificar_numero_float();
                    break;
                case 4:
                    cout << "Stock: ";
                    it.stock = Verificar_numero();
                    break;
                }
                if (x != 5) {
                    cout << endl << "+++++++++++++++++++++ Datos Actualizados +++++++++++++++++++++" << endl;
                    Muestra_general_Productos(it);
                    Pausa();
                }
            } while (x != 5);
            return;
        }
    }
    cout << "Producto no encontrado..." << endl;
    Pausa();
    system("cls");
}

void Listar_productos(list<Producto>& Productos) {
    cout << "////////////////////////////////// Lista de Productos //////////////////////////////////" << endl << endl;
    if (Productos.empty()) {
        cout << "La lista esta vacia..." << endl;;
        Pausa();
        return;
    }
    for (auto& it : Productos) {
        cout << "---------------------------------------------------------------------------------------------" << endl;
        cout << "Id: " << it.id_Producto << endl;
        cout << "Nombre: " << it.nombre << endl;
        cout << "Categoria: " << it.categoria << endl;
        cout << "Precio: " << it.precio << endl;
        cout << "Stock: " << it.stock << endl;
        cout << "---------------------------------------------------------------------------------------------" << endl;
    }
    Pausa();
}

void Muestra_general_Productos(const Producto& C) {
    cout << "----------------------------------------------------------------------------------------------------" << endl;
    cout << "Id: " << C.id_Producto << endl;
    cout << "Nombre: " << C.nombre << endl;
    cout << "Categoria: " << C.categoria << endl;
    cout << "Precio: " << C.precio << endl;
    cout << "Stock: " << cate[C.stock-1] << endl;
    cout << "----------------------------------------------------------------------------------------------------" << endl;
}

void Muestra_rapida_productos(list<Producto>& Productos) {
    for (auto& it : Productos) {
        cout << "Id: " << it.id_Producto << " | " << "Producto: " << it.nombre << " # ";
    }
    
}

//Funciones para el sistema-----------------------------------------------------------------------------------------------------------------------

int id_Generador(const list<Cliente>& Clientes) {
    if (Clientes.empty()){
        return 1;
    }
    return Clientes.back().id_Cliente + 1;
}
int id_Generador(const list<Producto>& Productos) {
    if (Productos.empty()) {
        return 1;
    }
    return Productos.back().id_Producto + 1;
}
int id_Generador(const list<Factura>& Facturas) {
    if (Facturas.empty()) {
        return 1;
    }
    return Facturas.back().id_Factura + 1;
}



int Verificar_numero() {
    int numero;
    while (true) {
        if (cin >> numero) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return numero;
        }
        else {
            cout << "------Entrada invalida. Solo se permiten numeros------" << endl;
            cout << "Ingrese solo numeros: ";
            cin.clear(); // limpia el estado de error
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // limpia el buffer
        }
    }
}

float Verificar_numero_float() {
    float numero;
    while (true) {
        if (cin >> numero) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return numero;
        }
        else {
            cout << "------Entrada invalida. Solo se permiten numeros------" << endl;
            cout << "Ingrese solo numeros: ";
            cin.clear(); // limpia el estado de error
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // limpia el buffer
        }
    }
}

void Pausa() {
    cout << endl << "Presiona ENTER para continuar...";
    if (cin.peek() == '\n') {
        cin.get();  // Si ya hay un ENTER pendiente, lo consume
    }
    else {
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Limpia basura
        cin.get();  // Espera un ENTER real
    }
}

int Verificar_Rango(int a, int b) {
    int x = 0;
    while (true) { //Verificacion de Entrada
        //cout << "Ingrese el numero de la opcion: ";
        if (cin >> x && x >= a && x <= b) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');//Limpiar buffer
            return x;
        }
        cout << "Selcione una de las opciones: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}