#include <iostream>
using namespace std;

class Reloj {
	private:
		int horas;
		int minutos;
		int segundos;
		int bateria;
	public:
		Reloj(int, int, int, int);
		int getHoras();
		int getMinutos();
		int getSegundos();
		int getBateria();
		bool estaParado();
		bool ajustarHora(int, int, int);
		void tic_tac(bool&);
		void avanza(int, int, int, bool&);
		void atrasa(int, int, int, bool&);
		void recargaBateria(int, bool&);
		void horaFormato12h();
		void horaFormato24h();
};

Reloj::Reloj(int h, int m, int s, int b) {
	if ((h >= 0 && h <= 23) && (m >= 0 && m <= 59) && (s >= 0 && s <= 59) && (b >= 0 && b <= 100)) {
		horas = h;
		minutos = m;
		segundos = s;
		bateria = b;
	} else {
		horas = 0;
		minutos = 0;
		segundos = 0;
		bateria = 0;
	}
}

int Reloj::getHoras() {
	return horas;
}

int Reloj::getMinutos() {
	return minutos;
}

int Reloj::getSegundos() {
	return segundos;
}

int Reloj::getBateria() {
	return bateria;
}

bool Reloj::estaParado() {
	if (bateria == 0) {
		return true;
	} else {
		return false;
	}
}

bool Reloj::ajustarHora(int h, int m, int s) {
	if ((h >= 0 && h <= 23) && (m >= 0 && m <= 59) && (s >= 0 && s <= 59)) {
		horas = h;
		minutos = m;
		segundos = s;
		return true;
	} else {
		return false;
	}
}

void Reloj::tic_tac(bool& ok) {
	if (estaParado()) {
		ok = false;
	} else {
		bateria--;
		segundos++;
		if (segundos >= 60) {
			segundos = 0;
			minutos++;
			if (minutos >= 60) {
				minutos = 0;
				horas++;
				if (horas >= 24) {
					horas = 0;
				}
			}
		}
		ok = true;
	}
}

void Reloj::avanza(int h, int m, int s, bool& ok) {
	if (h >= 0 && m >= 0 && s >= 0) {
		segundos = segundos + s;
		while (segundos >= 60) {
			segundos = segundos - 60;
			minutos++;
		}

		minutos = minutos + m;
		while (minutos >= 60) {
			minutos = minutos - 60;
			horas++;
		}

		horas = horas + h;
		while (horas >= 24) {
			horas = horas - 24;
		}
		ok = true;
	} else {
		ok = false;
	}
}

void Reloj::atrasa(int h, int m, int s, bool& ok) {
	if (h >= 0 && m >= 0 && s >= 0) {
		segundos = segundos - s;
		while (segundos < 0) {
			segundos = segundos + 60;
			minutos--;
		}

		minutos = minutos - m;
		while (minutos < 0) {
			minutos = minutos + 60;
			horas--;
		}

		horas = horas - h;
		while (horas < 0) {
			horas = horas + 24;
		}
		ok = true;
	} else {
		ok = false;
	}
}

void Reloj::recargaBateria(int b, bool& r) {
	if (b > 0 && (bateria + b) <= 100) {
		bateria += b;
		r = true;
	} else {
		r = false;
	}
}

void Reloj::horaFormato24h() {
	if (horas < 10) cout << "0";
	cout << horas << ": ";
	if (minutos < 10) cout << "0";
	cout << minutos << ":";
	if (segundos < 10) cout << "0";
	cout << segundos << endl;
}

void Reloj::horaFormato12h() {
	int h12;
	string periodo;

	if (horas == 0) {
		h12 = 12;
		periodo = "am";
	} else if (horas < 12) {
		h12 = horas;
		periodo = "AM";
	} else if (horas == 12) {
		h12 = 12;
		periodo = "PM";
	} else {
		h12 = horas - 12;
		periodo = "PM";
	}

	if (h12 < 10) cout << "0";
	cout << h12 << ":";
	if (minutos < 10) cout << "0";
	cout << minutos << ":";
	if (segundos < 10) cout << "0";
	cout << segundos << " " << periodo << endl;
}

int main() {
	bool ok, r;
	Reloj r1(14, 30, 0, 50);

	int op, subOp, h, m, s, carga;

	do {
		cout << "\n--------Menu Reloj----- \n";
		cout << "1. Consultar hora \n";
		cout << "2. Ajustar hora \n";
		cout << "3. tic-tac(avanzar un segundo) \n";
		cout << "4. Adelantar o atrasar reloj \n";
		cout << "5. Recargar bateria \n";
		cout << "6. Consultar nivel de bateria \n";
		cout << "7. Salir \n";
		cout << "Opcion: ";
		cin >> op;

		switch (op) {
			case 1:
				cout << "1. Formato 12h \n 2. Formato 24h: ";
				cin >> subOp;
				if (subOp == 1) {
					cout << "Hora: ";
					r1.horaFormato12h();
				} else if (subOp == 2) {
					cout << "Hora: ";
					r1.horaFormato24h();
				} else {
					cout << "****Opcion invalida****\n";
				}
				break;

			case 2:
				cout << "Ingrese horas, minutos y segundos: ";
				cin >> h >> m >> s;
				if (r1.ajustarHora(h, m, s)) {
					cout << "***Operacion realizada con exito****\n";
					cout << "Hora actual: ";
					r1.horaFormato24h();
				} else {
					cout << "****invalida****\n";
				}
				break;

			case 3:
				r1.tic_tac(ok);
				if (ok) {
					cout << "***Operacion realizada con exito****\n";
					cout << "Hora actual: ";
					r1.horaFormato24h();
					cout << "Bateria: " << r1.getBateria() << "%" << endl;
				} else {
					cout << "****Reloj parado****\n";
				}
				break;

			case 4:
				cout << "1. Adelantar \n 2. Atrasar: ";
				cin >> subOp;
				cout << "Ingrese horas, minutos y segundos: ";
				cin >> h >> m >> s;
				if (subOp == 1) {
					r1.avanza(h, m, s, ok);
				} else if (subOp == 2) {
					r1.atrasa(h, m, s, ok);
				} else {
					ok = false;
				}

				if (ok) {
					cout << "***Operacion realizada con exito****\n";
					cout << "Hora actual: ";
					r1.horaFormato24h();
				} else {
					cout << "****invalido****\n";
				}
				break;

			case 5:
				cout << "Cantidad de bateria a recargar: ";
				cin >> carga;
				r1.recargaBateria(carga, r);
				if (r) {
					cout << "***Operacion realizada con exito****\n";
					cout << "Bateria: " << r1.getBateria() << "%" << endl;
				} else {
					cout << "****Modificacion invalida****\n";
					cout << "Bateria: " << r1.getBateria() << "%" << endl;
				}
				break;

			case 6:
				cout << "Bateria: " << r1.getBateria() << "%" << endl;
				if (r1.estaParado()) {
					cout << "Estado: Parado" << endl;
				} else {
					cout << "Estado: Funcionando" << endl;
				}
				break;

			case 7:
				cout << "\nSaliendo del programa \n";
				break;

			default:
				cout << "\nOpcion no valida. Intente de nuevo.\n";
		}
	} while (op != 7);

	return 0;
}

