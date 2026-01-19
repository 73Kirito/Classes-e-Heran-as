#include <iostream>
#include <string>
using namespace std;

class Veiculo {
private:
    string marca;
    string modelo;
    double combustivel; // Litros
    double capacidadeTanque;
public:
    Veiculo(string m, string mod, double cap) : marca(m), modelo(mod), combustivel(0), capacidadeTanque(cap) {}
    string getDescricao() const {
        return marca + " " + modelo;
    }
    void abastecer(double litros) {
        if (litros <= 0) {
            cout << "Erro: Quantidade invalida.\n";
            return;
        }
        if (combustivel + litros > capacidadeTanque) {
            combustivel = capacidadeTanque;
            cout << "Tanque cheio! (Excesso descartado)\n";
        } else {
            combustivel += litros;
        }
        cout << "Abastecido. Nivel atual: " << combustivel << "L\n";
    }
    virtual void mostrarDetalhes() const {
        cout << "Veiculo: " << getDescricao() << " | Combustivel: " << combustivel << "L\n";
    }
protected:
    double getCombustivel() const { return combustivel; }
    void gastarCombustivel(double valor) {
        combustivel -= valor;
        if(combustivel < 0) combustivel = 0;
    }
};
class Carro : public Veiculo {
private:
    int numPassageiros;
public:
    Carro(string m, string mod, double cap, int passageiros) : Veiculo(m, mod, cap), numPassageiros(passageiros) {}
    void mostrarDetalhes() const override {
        Veiculo::mostrarDetalhes();
        cout << "Numero de Passageiros: " << numPassageiros << "\n";
    }
};
class Camiao : public Veiculo {
private:
    double cargaMax; // em toneladas
public:
    Camiao(string m, string mod, double cap, double carga) : Veiculo(m, mod, cap), cargaMax(carga) {}
    void viajar(float km) {
        double consumo = km * 0.5; 
        if (getCombustivel() >= consumo) {
            gastarCombustivel(consumo);
            cout << "Viagem de " << km << " km realizada com sucesso!\n";
        } else {
            cout << "Aviso: Combustivel insuficiente para a viagem de " << km << " km.\n";
        }
    }
    void mostrarDetalhes() {
        Veiculo::mostrarDetalhes();
        cout << "Carga Maxima: " << cargaMax << " toneladas\n";
    }
};
int main() {
    Carro meuCarro("Lamborghini", "SVJ", 50.0, 5);
    Camiao meuCamiao("Ford", "F150", 300.0, 20.0);

    // meuCarro.combustivel = 100; - Nao funciona, pois a classe onde está o combustivel está privada

    meuCarro.abastecer(40);
    meuCamiao.abastecer(200);

    meuCarro.abastecer(-10);
    meuCamiao.abastecer(5000);
    
    cout << "\nDetalhes do Carro:\n";
    meuCarro.mostrarDetalhes();

    cout << "\nDetalhes do Camiao:\n";
    meuCamiao.mostrarDetalhes();

    meuCamiao.viajar(300); 
    meuCamiao.viajar(200); 

    return 0;
}