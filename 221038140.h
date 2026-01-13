
//contador de contratos
int nContratos;

//struct para usinas
 typedef struct
  {
     unsigned long long int cnpj;
     char nome[50];
     char dataInicio[50];
     int potencia;


  } usina;

//struct para contratos
 typedef struct
  {
     unsigned long long int cnpjUsina;
     unsigned long long int cpfConsumidor;
     char dataInicio[50];
     int potenciaContratada;

  } contrato;

  //struct para consumidores
 typedef struct
  {
     unsigned long long int cpf;
     char nome[50];


  } consumidor;


