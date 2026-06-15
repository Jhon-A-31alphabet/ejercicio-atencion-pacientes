//clinica don fabio
#include <string>
#include <iostream>
#include <vector>
#include <queue>  // libreria para colas
#include <list> // libreria para lista enlazada
#include <algorithm>
#include <limits>


class paciente{
    std::string nombre;
    std::string sexo;
    int edad;
    int nivel_urgencia;

public:
    paciente(std::string nombre_, std::string sexo_, int edad_, int nivel_urgencia_)
      : nombre(std::move(nombre_)), sexo(std::move(sexo_)), edad(edad_), nivel_urgencia(nivel_urgencia_)
    {}

    std::string get_nombre() const { return nombre; }
    std::string get_sexo() const { return sexo; }
    int get_edad() const { return edad; }

    // si el valor es mayor a 3 o menor a 0 el programa pondra a ese paciente en la minima prioridad....
    int get_nivel_urgencia() const {
        if (nivel_urgencia > 3 || nivel_urgencia < 0) {
            return 0;
        }
        return nivel_urgencia;
    }
};

// comparador para priority_queue: mayor nivel_urgencia > mayor prioridad
struct comparador_prioridad {
    bool operator()(const paciente &a, const paciente &b) const {
        return a.get_nivel_urgencia() < b.get_nivel_urgencia();
    }
};

//contar a los mayores de 60 anios
int contar_mayores_de_60_rec(std::list<paciente>::const_iterator it,
                             std::list<paciente>::const_iterator end) {
    if (it == end) return 0;
    auto next_it = it; ++next_it;
    return (it->get_edad() > 60 ? 1 : 0) + contar_mayores_de_60_rec(next_it, end);
}

// a) Registrar paciente y agregar a cola priorizada
void registrar_paciente(std::vector<paciente> &registro_pacientes,std::priority_queue<paciente, std::vector<paciente>, comparador_prioridad> &cola_atencion,
                        const std::string &nombre, const std::string &sexo, int edad, int nivel_urgencia)
{
    paciente p(nombre, sexo, edad, nivel_urgencia);
    registro_pacientes.push_back(p);
    cola_atencion.push(p);
}

// e) Búsqueda lineal por nombre (devuelve índice o -1)
int buscar_paciente_por_nombre(const std::vector<paciente> &registro_pacientes, const std::string &nombre) {
    for (size_t i = 0; i < registro_pacientes.size(); ++i) {
        if (registro_pacientes[i].get_nombre() == nombre) return static_cast<int>(i);
    }
    return -1;
}

// f) Ordenar lista enlazada de atendidos por edad o por fecha (inserción)
void ordenar_atendidos(std::list<paciente> &historial_atendidos, bool sort_by_age) {
    if (sort_by_age) {
        historial_atendidos.sort([](const paciente &a, const paciente &b){
            return a.get_edad() < b.get_edad();
        });
    } else {
        historial_atendidos.reverse();
    }
}




 //Cancelar cita  almacenar en vector se uso un vector en vez de una pila, pues es mas eficiente y facil de usar.
void cancelar_cita(std::vector<paciente> &citas_canceladas, const paciente &p) {
    citas_canceladas.push_back(p);
}




bool reactivar_cita(std::vector<paciente> &citas_canceladas,
                    std::priority_queue<paciente, std::vector<paciente>, comparador_prioridad> &cola_atencion,
                    const std::string &nombre)
{
    for (size_t i = 0; i < citas_canceladas.size(); ++i) {
        if (citas_canceladas[i].get_nombre() == nombre) {
            paciente p = citas_canceladas[i];
            citas_canceladas[i] = citas_canceladas.back();
            citas_canceladas.pop_back();
            cola_atencion.push(p);
            return true;
        }
    }
    return false;
}

// Atender siguiente paciente: sacar de cola priorizada y añadir al historial (lista enlazada)
bool atender_siguiente(std::priority_queue<paciente, std::vector<paciente>, comparador_prioridad> &cola_atencion,
                       std::list<paciente> &historial_atendidos)
{
    if (cola_atencion.empty()) return false;
    paciente p = cola_atencion.top();
    cola_atencion.pop();
    historial_atendidos.push_back(p);
    return true;
}

// contar recursivamente cuántos atendidos son mayores de 60
int contar_mayores_de_60(const std::list<paciente> &historial_atendidos) {
    return contar_mayores_de_60_rec(historial_atendidos.cbegin(), historial_atendidos.cend());
}

// Utilidades de entrada
void limpiar_entrada() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

void mostrar_menu() {
    std::cout <<
    "\n--- Menu Clinica Don Fabio ---\n"
    "1) Registrar paciente\n"
    "2) Mostrar cola de atencion (resumen)\n"
    "3) Atender siguiente paciente\n"
    "4) Cancelar cita (por nombre)\n"
    "5) Reactivar cita cancelada (por nombre)\n"
    "6) Buscar paciente por nombre\n"
    "7) Mostrar historial de atendidos\n"
    "8) Ordenar historial por edad / invertir por fecha\n"
    "9) Contar recursivamente atendidos mayores de 60\n"
    "0) Salir\n"
    "Seleccione opcion:  ";
}

void mostrar_resumen_cola(std::priority_queue<paciente, std::vector<paciente>, comparador_prioridad> cola) {
    std::cout <<  "\x1b[32;1m"<<"Cola (de mayor a menor prioridad):\n"<<"\x1b[0m";
    int i = 1;
    while (!cola.empty()) {
        const paciente &p = cola.top();
        std::cout << i++ << ") " << p.get_nombre() << " - edad: " << p.get_edad()
                  << " - urg: " << p.get_nivel_urgencia() << '\n';
        cola.pop();
    }
    if (i == 1) std::cout << "(vacía)\n";
}

void mostrar_historial(const std::list<paciente> &historial) {
    if (historial.empty()) {
        std::cout <<  "\x1b[32;1m"<< "Historial vacío.\n"<<"\x1b[0m";
        return;
    }
    int i = 1;
    for (const auto &p : historial) {
        std::cout << i++ << ") " << p.get_nombre() << " - edad: " << p.get_edad()
                  << " - urg: " << p.get_nivel_urgencia() << '\n';
    }
}

int main ()
{
    std::vector <paciente> registro_pacientes; //<- en este vetor se almacenaran los pacientes registrados
    std::priority_queue<paciente, std::vector<paciente>, comparador_prioridad> cola_atencion;
    std::vector<paciente>citas_canceladas;  //<- no se uso una pila por que la pila es mas deficiente y no permite un acceso aleatorio
    //por ende no tiene sentido usar una pila en este caso...

    std::list<paciente> historial_atendidos; // c) registro histórico mediante lista enlazada

    bool running = true;
    while (running) {
        mostrar_menu();
        int opcion;
        if (!(std::cin >> opcion)) {
            limpiar_entrada();
            std::cout << "Entrada no valida.\n";
            continue;
        }
        limpiar_entrada();

        switch (opcion) {
            case 1: {
                std::string nombre, sexo;
                int edad, urg;
                std::cout << "Nombre: "; std::getline(std::cin, nombre);
                std::cout << "Sexo: "; std::getline(std::cin, sexo);
                std::cout << "Edad: "; if (!(std::cin >> edad)) { limpiar_entrada(); std::cout<<"Edad no valida.\n"; break; }
                std::cout << "Nivel de urgencia (0-3): "; if (!(std::cin >> urg)) { limpiar_entrada(); std::cout<<"Urgencia no valida.\n"; break; }
                limpiar_entrada();
                registrar_paciente(registro_pacientes, cola_atencion, nombre, sexo, edad, urg);
                std::cout << "Paciente registrado y agregado a la cola.\n";
                break;
            }
            case 2:
                mostrar_resumen_cola(cola_atencion);
                break;
            case 3: {
                if (atender_siguiente(cola_atencion, historial_atendidos)) {
                    std::cout <<"\x1b[32;1m"<< "Se atendio al siguiente paciente.\n"<<"\x1b[0m";
                } else {
                    std::cout <<"\x1b[32;1m"<< "No hay pacientes en la cola.\n"<<"\x1b[0m";
                }
                break;
            }
            case 4: {
                std::string nombre;
                std::cout << "Nombre a cancelar: "; std::getline(std::cin, nombre);
                int idx = buscar_paciente_por_nombre(registro_pacientes, nombre);
                if (idx != -1) {
                    cancelar_cita(citas_canceladas, registro_pacientes[idx]);
                    std::cout << "Cita cancelada y guardada en canceladas.\n";
                } else {
                    std::cout << "No se encontro paciente en registro.\n";
                }
                break;
            }
            case 5: {
                std::string nombre;
                std::cout << "Nombre a reactivar: "; std::getline(std::cin, nombre);
                if (reactivar_cita(citas_canceladas, cola_atencion, nombre)) {
                    std::cout << "Cita reactivada y puesta en la cola.\n";
                } else {
                    std::cout << "No se encontro en canceladas.\n";
                }
                break;
            }
            case 6: {
                std::string nombre;
                std::cout << "Nombre a buscar: "; std::getline(std::cin, nombre);
                int idx = buscar_paciente_por_nombre(registro_pacientes, nombre);
                if (idx != -1) {
                    const paciente &p = registro_pacientes[idx];
                    std::cout << "Encontrado: " << p.get_nombre() << " - sexo: " << p.get_sexo()
                              << " - edad: " << p.get_edad() << " - urg: " << p.get_nivel_urgencia() << '\n';
                } else {
                    std::cout << "No encontrado.\n";
                }
                break;
            }
            case 7:
                mostrar_historial(historial_atendidos);
                break;
            case 8: {
                std::cout << "1) Ordenar por edad ascendente\n2) Invertir por fecha (reverse)\nElija: ";
                int op; if (!(std::cin >> op)) { limpiar_entrada(); std::cout<<"Opcion invalida.\n"; break; }
                limpiar_entrada();
                if (op == 1) ordenar_atendidos(historial_atendidos, true);
                else ordenar_atendidos(historial_atendidos, false);
                std::cout << "Operacion realizada.\n";
                break;
            }
            case 9: {
                int cnt = contar_mayores_de_60(historial_atendidos);
                std::cout << "Pacientes atendidos mayores de 60: " << cnt << '\n';
                break;
            }
            case 0:
                running = false;
                break;
            default:
                std::cout << "Opcion no valida.\n";
        }
    }

    std::cout << "Saliendo...\n";
    return 0;
}

