#include<iostream>
#include"turbina.hpp"
#include<cmath>

turbina::turbina(const char *datos)
{
    FILE *f=fopen(datos,"rb");
    fseek(f,0,SEEK_END);
    int cant=ftell(f);
    tam=(cant/sizeof(double))/4;
    fseek(f,0,SEEK_SET);
    t=new double[tam];
    vv=new double[tam];
    v=new double[tam];
    I=new double[tam];
    for(int i=0;i<tam;i++)
    {
        fread(&t[i],sizeof(double),1,f);
        fread(&vv[i],sizeof(double),1,f);
        fread(&v[i],sizeof(double),1,f);
        fread(&I[i],sizeof(double),1,f);
    }
    fclose(f);
}
turbina::~turbina()
{
    delete[]t;
    delete[]vv;
    delete[]v;
    delete[]I;
}
void turbina::velocidad()
{
    vvmax=vv[0];
    vvmin=vv[0];
    double s=0.0;
    for(int i=0;i<tam;i++)
    {
        s=s+vv[i];
        if(vv[i]>vvmax)
        {
            vvmax=vv[i];
        }
        if(vv[i]<vvmin)
        {
            vvmin=vv[i];
        }
    }
    vvmedia=s/tam;
}
void turbina::tension()
{
    vmax=v[0];
    vmin=v[0];
    double s=0.0;
    for(int i=0;i<tam;i++)
    {
        s=s+v[i];
        if(v[i]>vmax)
        {
            vmax=v[i];
        }
        if(v[i]<vmin)
        {
            vmin=v[i];
        }
    }
    vmedia=s/tam;
}
void turbina::corriente()
{
    Imax=I[0];
    Imin=I[0];
    double s=0.0;
    for(int i=0;i<tam;i++)
    {
        s=s+I[i];
        if(I[i]>Imax)
        {
            Imax=I[i];
        }
        if(I[i]<Imin)
        {
            Imin=I[i];
        }
    }
    Imedia=s/tam;
}
void turbina::potencia()
{
    double s=0.0;
    double p;
    for(int i=0;i<tam;i++)
    {
        p=v[i]*I[i];
        if(i==0)
        {
            pmax=p;
            pmin=p;
        }
        else
        {
            if(p>pmax)
            {
                pmax=p;
            }
            if(p<pmin)
            {
                pmin=p;
            }
        }
        s=s+p;
    }
    pmedia=s/tam;
}
void turbina::energia()
{
    double s=0.0;
    for(int i=0;i<tam;i++)
    {
        s=s+(v[i]*I[i]);
    }
    etotal=(s*(t[1]-t[0]))/(1000*3600);
}
void turbina::print()
{
    FILE *f=fopen("report.txt","w");
    fprintf(f,"velocidad de viento max: %lf,min: %lf,media: %lf\n",vvmax,vvmin,vvmedia);
    fprintf(f,"tension max: %lf,min: %lf, media: %lf\n",vmax,vmin,vmedia);
    fprintf(f,"corriente max: %lf,min: %lf,media: %lf\n",Imax,Imin,Imedia);
    fprintf(f,"potencia max: %lf,min: %lf,media: %lf\n",pmax,pmin,pmedia);
    fprintf(f,"energia entregada a la red electrica: %lf\n",etotal);
    fclose(f);
}
double turbina::dinero()
{
    double din=0;
    if(etotal<=50)
    {
        din=117.7879+(etotal*4.9348);
    }
    else
    {
        din=117.7879+(50*4.9348)+((etotal-50)*4.8924);
    }

    return din;
}
int turbina::correlacion()
{
    double num=0.0;
    double den1=0.0;
    double den2=0.0;
    for(int i=0;i<tam;i++)
    {
        num=num+((vv[i]-vvmedia)*((v[i]*I[i])-pmedia));
        den1=den1+((vv[i]-vvmedia)*(vv[i]-vvmedia));
        den2=den2+(((v[i]*I[i])-pmedia)*((v[i]*I[i])-pmedia));
    }
    double res=num/sqrt(den1*den2);
    if(res>0.5)
    {
        return 1;
    }
    else
    {
        return 0;
    }

}
int turbina::cortes()
{
    int c=0;
    int corte=0;
    for(int i=0;i<tam;i++)
    {
        double p=v[i]*I[i];
        if(p<10.0)
        {
            if(corte==0)
            {
                c++;
                corte=1;   
            }
        }
        else
        {
            corte=0;
        }
    }

    return c;
}