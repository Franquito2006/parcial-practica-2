#include<iostream>
#include"turbina.hpp"

int main()
{
    turbina v("wind_turbine.dat");
    v.velocidad();
    v.tension();
    v.corriente();
    v.potencia();
    v.energia();
    v.print();
    double dinero=v.dinero();
    std::cout<<"dinero inyectado en la red electrica: "<<dinero<<std::endl;
    int corre=v.correlacion();
    std::cout<<"la correlacion es de "<<corre<<std::endl;
    int c=v.cortes();
    std::cout<<"hubieron "<<c<<" cortes registrados en el periodo de tiempo medido"<<std::endl;

    return 0;
}