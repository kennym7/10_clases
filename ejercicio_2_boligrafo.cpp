#include <iostream>
using namespace std; 

class Boligrafo{
	private: 
		int tinta; 
		string color;
		bool c;
		bool t; 
		bool r;
	public: 
		Boligrafo(); 
		void setColor(string,bool&);
		string getColor();
		void mostrarEstado();
		int getTinta();
		void escribir(int, bool&);
		void recargar(int,bool&); 
};

Boligrafo::Boligrafo(){
	tinta = 100; 
	color = "azul";
}



void Boligrafo::setColor(string _color, bool& c){
	color = _color;
	if ((color == "azul") || (color == "rojo") || (color == "negro")||(color == "verde")){
		c=true; 
	}
	else{
		c=false;
	}
	
}
void Boligrafo::escribir(int _tinta, bool& t){
	if(_tinta>0 && tinta - _tinta>0){
		tinta = tinta - _tinta;
		t=true; 
	}else{
		t=false; 
	}
	
}

string Boligrafo::getColor(){
	return color; 
}
int Boligrafo::getTinta(){
	return tinta; 
}
void Boligrafo::recargar(int re, bool& r){
	if (re+tinta<100 && re>0){
		tinta +=re;
		r=true;
	}else{
		r=false;
	}
}

int main (){
	bool t,r,c;
	Boligrafo b1;
	int tin,recarga,escrito,op;
	string col;

	do{
	cout<<"\n--------Menu boligrafo---------- \n";
	cout<<"1. escribir tinta \n";
	cout<<"2. recargar tinta \n";
	cout<<"3. cambiar color \n";
	cout<<"4. consultar el estado del boligrafo\n";
	cout<<"5. salir\n";
	cin>>op;
	switch(op){
		case 1:
			cout<<"cantidad para escribir: ";
			cin>>escrito;
			b1.escribir(escrito, t);
			if(t){
				cout<<"***Operacion realizada con exito****\n";
				cout<<"Tinta: "<<b1.getTinta()<<endl;
				cout<<"Color: "<<b1.getColor()<<endl;
			}else {
				cout<<"****modificacion invalida****\n";
				cout<<"Tinta: "<<b1.getTinta()<<endl;
				cout<<"Color: "<<b1.getColor()<<endl;
				
			}
			break;
		case 2:
			cout<<"cantidad de recarga: ";
			cin>>recarga; 
			b1.recargar(recarga,r);
			if(r){
				cout<<"***Operacion realizada con exito****\n";
				cout<<"Tinta: "<<b1.getTinta()<<endl;
				cout<<"Color: "<<b1.getColor()<<endl;
			}else {
				cout<<"****modificacion invalida****\n";
				cout<<"Tinta: "<<b1.getTinta()<<endl;
				cout<<"Color: "<<b1.getColor()<<endl;
				
			}
			break;
		case 3: 
			cout<<"Color: ";
			cin>>col;
			b1.setColor(col,c);
			if(c){
				cout<<"***Operacion realizada con exito***\n";
				cout<<"Tinta: "<<b1.getTinta()<<endl;
				cout<<"Color: "<<b1.getColor()<<endl;		
			} else{
				cout<<"****Modificacion invalida****\n";
				cout<<"Tinta: "<<b1.getTinta()<<endl;
				cout<<"Color: "<<b1.getColor()<<endl;
			}
			break;
		case 4:
				cout<<"Tinta: "<<b1.getTinta()<<endl;
				cout<<"Color: "<<b1.getColor()<<endl;
			break;
        case 5:
                cout << "\nSaliendo del programa \n";
                break;

            default:
                cout << "\n opcion no valida. Intente de nuevo.\n";
        }
	}while(op!=5);
			
	return 0; 
}
