#pragma once

class turbina
{
    private:
    double *t;
    double *vv;
    double *v;
    double *I;
    int tam;
    double vvmax,vvmin,vvmedia;
    double vmax,vmin,vmedia;
    double Imax,Imin,Imedia;
    double pmax,pmin,pmedia;
    double etotal;
    public:
    turbina(const char *datos);
    ~turbina();
    void velocidad();
    void tension();
    void corriente();
    void potencia();
    void energia();
    void print();
    double dinero();
    int correlacion();
    int cortes();
};