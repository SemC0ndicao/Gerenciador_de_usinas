#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <math.h>
#include <locale.h>
#include "221038140.h"




//�rea para declarar fun��es
void menu ();

void funcCadUsina ();

void cadConsumidor();

void cadContrato();

void consulta ();

void consultaConsumidor ();

void removeUsina ();

void removeConsumidor ();

void encerra ();




int CPF(unsigned long long int cpf_completo);

void CPFduplo(unsigned long long int CPF);

void CNPJduplo(unsigned long long int CNPJ);









int main()
{
    //fun��o para caracteres especiais
setlocale(LC_ALL,"Portuguese");
//inicia a corrente de fun��es
  menu ();








  return(0);
}

//menu
void menu () {

    int cMenu;
    fflush(stdin);
//corpo do menu
printf ("---------------------------------------------------\n");
    printf ("MENU PRINCIPAL\n");
    printf ("selecione uma op��o\n\n");

    printf ("1) Cadastrar Usina\n");
    printf ("2) Cadastrar Consumidor\n");
    printf ("3) Cadastrar Contrato entre Consumidor e Usina\n");
    printf ("4) Consultar Usina Cadastrada\n");
    printf ("5) Consultar Consumidor Cadastrado\n");
    printf ("6) Excluir Usina\n");
    printf ("7) Excluir Consumidor\n");
    printf ("8) Encerrar Programa\n");

//switch para cada fun��o do menu
    scanf("%d", &cMenu);

    switch (cMenu){

        case 1:
        funcCadUsina();
        break;

        case 2:
        cadConsumidor();
        break;

        case 3:
        cadContrato();
        break;

        case 4:
        consulta ();
        break;

        case 5:
        consultaConsumidor ();
        break;

        case 6:
        removeUsina();
        break;

        case 7:
        removeConsumidor ();
        break;

        case 8:
        encerra ();
        break;

        default:
        printf("Op��o Inv�lida\n");
        system("pause");
        system("cls");
        fflush(stdin);
        menu ();
        break;
    }

 return;
}




//cadastrador de usina
void funcCadUsina () {

    system("cls");
    //setar arquivos e vari�veis
    FILE* UsinasArq;
    UsinasArq = fopen("UsinasArq.txt", "ab");
    usina cadUsina;

    printf("                 CADASTRADOR DE USINAS\n\n");
//pedir dados
fflush(stdin);
  printf ("digite o cnpj\n");
  scanf("%llu", &cadUsina.cnpj);


fflush(stdin);

  printf ("digite o nome\n");
  fgets(cadUsina.nome, 50, stdin);

  printf ("digite a data de cria��o\n");
  fgets(cadUsina.dataInicio, 50 , stdin);

  printf ("digite a pot�ncia que ser� produzida\n");
  scanf("%d", &cadUsina.potencia);
  fflush(stdin);

//fun��o para n�o aceitar entradas inv�lidadas para pot�ncia
    while (cadUsina.potencia == NULL){
        printf("Por favor, insira uma pot�ncia v�lida\n");
        scanf("%d", &cadUsina.potencia);
        fflush(stdin);

    }

//grava dados no banco e fecha o arquivo
  fwrite(&cadUsina, sizeof(usina), 1, UsinasArq);
  fclose(UsinasArq);



  printf("Usina Cadastrada com sucesso\n\n");
  system("pause");
  system("cls");
  fflush(stdin);

    menu();




    return ;

}




//cadastrador de consumidor
void cadConsumidor(){

system("cls");
//setando arquivos e vari�veis
    FILE* consArq;
    consArq = fopen("consArq.txt", "ab");
    consumidor cadCons;
    int V;
    printf("                 CADASTRADOR DE CONSUMIDOR\n\n");

  fflush(stdin);

//pedindo dados
  printf ("digite o cpf\n");
  scanf("%llu", &cadCons.cpf);

fflush(stdin);
//fun��o para n�o aceitar cpf inv�lido
V = CPF (cadCons.cpf);
         if(V == 0){

        printf("Cpf inv�lido, por favor, insira os dados novamente\n");
        system("pause");
        fclose(consArq);
        fflush(stdin);
        cadConsumidor();

         }
//fun��o para n�o aceitar cpf repetido
 CPFduplo(cadCons.cpf);

  printf ("digite o nome\n");
  fgets(cadCons.nome, 50, stdin);

  fflush(stdin);
//salvando informa��es no banco de dados
  fwrite(&cadCons, sizeof(consumidor), 1, consArq);
  fclose(consArq);



  printf("Consumidor Cadastrado com sucesso\n\n");
  system("pause");
  system("cls");
  fflush(stdin);

    menu();

    return ;

}




//cadastrador de contrato
void cadContrato(){

system("cls");
//setando arquivos e vari�veis
    FILE* ContratoArq;
    FILE* usinaArq;
    FILE* usinasArqTemp;
    int V;

    ContratoArq = fopen("ContratoArq.txt", "ab");

    usinaArq = fopen ("UsinasArq.txt", "rb");
    usinasArqTemp = fopen ("usinasArqTemp.txt", "ab");

    usina contUsina;
    contrato cadContrato;

    printf("                 CADASTRADOR DE CONTRATOS\n\n");

//pedindo dados
fflush(stdin);
  printf ("digite o da empresa cnpj\n");
  scanf("%llu", &cadContrato.cnpjUsina);

  fflush(stdin);

  printf ("digite o cpf do cliente\n");
  scanf("%llu", &cadContrato.cpfConsumidor);

  V = CPF(cadContrato.cpfConsumidor);

 while(V == 0){

        printf("Cpf inv�lido, por favor, insira os dados novamente\n");

        fflush(stdin);
        scanf("\n%llu\n", &cadContrato.cpfConsumidor);
        V = CPF(cadContrato.cpfConsumidor);

         }
  fflush(stdin);

  printf ("digite a data de in�cio\n");
  fgets(cadContrato.dataInicio, 50, stdin);

  printf ("digite a pot�ncia contratada\n");
  scanf("%d", &cadContrato.potenciaContratada);

//fun��o contra pot�ncia inv�lida

      while (cadContrato.potenciaContratada == NULL){
        printf("Por favor, insira uma pot�ncia v�lida\n");
        scanf("%d", &cadContrato.potenciaContratada);
        fflush(stdin);
}

//fun��o para subtrair a pot�ncia contratada da pot~encia ofertada pela usina
while(fread(&contUsina, sizeof(usina), 1,usinaArq )==1){

    if(contUsina.cnpj == cadContrato.cnpjUsina){

    contUsina.potencia = contUsina.potencia - cadContrato.potenciaContratada;
    fwrite(&contUsina, sizeof(usina), 1, usinasArqTemp);

    }else{

    fwrite(&contUsina, sizeof(usina), 1, usinasArqTemp);

    }
}

//salvar e fechar arquivos do banco de dados
nContratos ++;
  fwrite(&cadContrato, sizeof(contrato), 1, ContratoArq);
  fwrite(&nContratos, sizeof(int), 1, ContratoArq);

  printf("%d", nContratos);
  fclose(ContratoArq);
  fclose(usinaArq);
  fclose(usinasArqTemp);
  remove("UsinasArq.txt");
  rename("usinasArqTemp.txt", "UsinasArq.txt");
getchar();


  printf("Contrato Cadastrada com sucesso\n\n");
  system("pause");
  system("cls");

    fflush(stdin);

    menu();


    return;


}




//mostra usinas existentes e seus contratos
void consulta (){
    system("cls");
    //setando arquivos e vari�veis
FILE* UsinasArq;
FILE* contArq;
usina cadUsina;
contrato cont;


contArq = fopen ("ContratoArq.txt", "rb");
UsinasArq = fopen("UsinasArq.txt", "rb");
printf("                  LISTA DE USINAS\n\n");

//fun��o que l� o arquivo e printa ele sistem�ticamente por meio do while
while(fread(&cadUsina, sizeof(usina), 1, UsinasArq)== 1 ){

  printf("cnpj: %llu\n", cadUsina.cnpj);
  printf("\nnome: %s\n", cadUsina.nome);
  printf("Data: %s\n", cadUsina.dataInicio);
  printf("Potencia restante: %d\n", cadUsina.potencia);

//fun��o para mostrar os contratos juntamente das suas respectivas usinas
  for(nContratos = nContratos;nContratos >= 0 ;nContratos --){
 fread(&cont, sizeof(contrato), 1, contArq);
    if(cadUsina.cnpj == cont.cnpjUsina) {
            printf("\nCONTRATOS DA USINA\n");
            printf("\nCPF do consumidor: %llu\n", cont.cpfConsumidor);
            printf("Data do contrato: %s", cont.dataInicio);
            printf("Pot�ncia contratada: %d\n", cont.potenciaContratada);
    }
}

printf("______________________________________\n\n");

        }



//fechando arquivos
fclose(contArq);
fclose(UsinasArq);
system("pause");
system("cls");
fflush(stdin);
menu();
}




//mostra consumidores cadastrados e seus contratos
void consultaConsumidor (){
    system("cls");
    //setando arquivos e vari�veis
FILE* consArq;
FILE* contArq;
contrato cont;
consumidor cons;
int a;
a= 1;

consArq = fopen("consArq.txt", "rb");
contArq = fopen("contratoArq.txt", "rb");
printf("                  LISTA DE consumidores\n\n");

//fun��o que l� e printa o arquivo sistematicamente por meio do while
while(fread(&cons, sizeof(consumidor), 1, consArq)== 1 ){

  printf("cpf: %llu\n", cons.cpf);
  printf("nome: %s\n", cons.nome);

  printf("CONTRATOS DESTE CONSUMIDOR\n");
//fun��o para mostrar os contratos de cada consumidor
 fread(&cont, sizeof(contrato), 1, contArq);
    if(cons.cpf == cont.cpfConsumidor) {
            printf("CPNJ do Fornecedor: %llu\n", cont.cnpjUsina);
            printf("Data do Contrato: %s\n", cont.dataInicio);
            printf("Pot�ncia Contratada: %d\n", cont.potenciaContratada);
    }

  printf("______________________________________\n\n");


}
//fechando arquivos
fclose(contArq);
fclose(consArq);
system("pause");
system("cls");
fflush(stdin);
menu();
}




//6 exclui usinas e seus contratos
void removeUsina(){

    system("cls");
//setando arquivos e vari�veis
    FILE *UsinasArq;
    FILE *UsinasArqTemp;
    FILE* contArq;
    FILE* contArqTemp;

    contrato cont;
    usina cadUsina;
    unsigned long long int cnpj;

    UsinasArq = fopen ("UsinasArq.txt", "rb");
    UsinasArqTemp = fopen ("UsinasArqTemp.txt", "ab");

    contArq = fopen ("ContratoArq.txt", "rb");
    contArqTemp = fopen ("ContratoArqTemp.txt", "ab");

//pedir cnpj para exclus�o
    fflush(stdin);
    printf("digite o cnpj da usina que deseja excluir\n");
    scanf("%llu", &cnpj);

/*loop similar � fun��o anterior, l� o arquivo e copia sem
a parte que deve ser exclu�da, depois exclui o arquivo original
e renomeia o novo*/
    while(fread(&cadUsina, sizeof(usina), 1, UsinasArq) == 1){

        if(cnpj != cadUsina.cnpj){

            fwrite(&cadUsina, sizeof(usina), 1, UsinasArqTemp);
        }
   }

   while(fread(&cont, sizeof(contrato), 1, contArq) == 1){

        if(cnpj != cont.cnpjUsina ){

            fwrite(&cont, sizeof(contrato), 1, contArqTemp);
        }
   }

//fechando, excluindo e renomendo arquivos
   fclose(UsinasArq);
   fclose(UsinasArqTemp);

   fclose(contArq);
   fclose(contArqTemp);

   remove("ContratoArq.txt");
   rename("ContratoArqTemp.txt", "ContratoArq.txt");

   remove("UsinasArq.txt");
   rename("UsinasArqTemp.txt", "UsinasArq.txt");

   printf("Usina exclu�da com sucesso\n");
   getch();
system("cls");
   menu();







}




//remove consumidores e seus contratos
void removeConsumidor (){

    system("cls");
//setando arquivos e vari�veis
    FILE* consArq;
    FILE* consArqTemp;

    FILE* contArq;
    FILE* contArqTemp;

    FILE* usinaArq;
    FILE* usinasArqTemp;

    contrato cont;
    consumidor cons;

    usina contUsina;

    unsigned long long int cpf;
    int retornaPot;

    consArq = fopen ("consArq.txt", "rb");
    consArqTemp = fopen ("consArqTemp.txt", "ab");

    contArq = fopen ("ContratoArq.txt", "rb");
    contArqTemp = fopen ("ContratoArqTemp.txt", "ab");

    usinaArq = fopen ("UsinasArq.txt", "rb");
    usinasArqTemp = fopen ("usinasArqTemp.txt", "ab");

//pedindo cpf para exclus�o
    fflush(stdin);
    printf("digite o cpf do consumidor que deseja excluir\n");
    scanf("%llu", &cpf);


/*loop similar ao da fun��o anterior, por�m esse devolve a
pot�ncia contratada para a usina, tamb�m funciona com a
l�gica de copiar sem a parte que deseja excluir,
depois exclui o arquivo original e renomeia o novo
*/
    while(fread(&cons, sizeof(consumidor), 1, consArq) == 1){

        if(cpf != cons.cpf ){

            fwrite(&cons, sizeof(consumidor), 1, consArqTemp);
        }
   }
//arrumando contrato e devolvendo pot�ncia
    fread(&cont, sizeof(contrato), 1, contArq);

        if(cpf != cont.cpfConsumidor ){


            fwrite(&cont, sizeof(contrato), 1, contArqTemp);
            if(cpf == cont.cpfConsumidor ){

        retornaPot = cont.potenciaContratada;
  }
        }


  if(cpf == cont.cpfConsumidor ){

        retornaPot = cont.potenciaContratada;
  }

  while(fread(&contUsina, sizeof(usina), 1, usinaArq) ==1){
fread(&cont, sizeof(contrato), 1, contArq);
printf("%llu usi\n",contUsina.cnpj);
printf("%llu cont\n", cont.cnpjUsina);
    if(contUsina.cnpj == cont.cnpjUsina){

printf("%d 2\n", contUsina.potencia);

    contUsina.potencia = retornaPot + contUsina.potencia;
    fwrite(&contUsina, sizeof(usina), 1, usinasArqTemp);

    }else{

    fwrite(&contUsina, sizeof(usina), 1, usinasArqTemp);

    }
  }


//fechando, excluindo e renomeando arquivos
   fclose(consArq);
   fclose(consArqTemp);

   fclose(contArq);
   fclose(contArqTemp);

   fclose(usinaArq);
   fclose(usinasArqTemp);

   remove("UsinasArq.txt");
   rename("usinasArqTemp.txt", "UsinasArq.txt");

   remove("consArq.txt");
   rename("consArqTemp.txt", "consArq.txt");

   remove("ContratoArq.txt");
   rename("ContratoArqTemp.txt", "ContratoArq.txt");

   printf("Consumidor exclu�do com sucesso\n");
   getch();
system("cls");
   menu();







}




//encerra o programa
void encerra () {

system("cls");
printf("te espero em breve");


return;

}





//fun��o para travar cadastro de cpf j� cadastrado
void CPFduplo(unsigned long long int CPF){

/* sendo uma vers�o simplificada da fun��o que mostra as usinas,
ele s� l� o arquivo e tem uma condicional para denunciar cpf repetido,
que reinicia a fun��o com uma mensagem de cpf repetido */
FILE* cpfCons;
consumidor cons;

cpfCons = fopen("consArq.txt", "rb");

while(fread(&cons, sizeof(consumidor), 1, cpfCons) == 1){

        if(CPF == cons.cpf ){

            printf("\nCPF j� cadastrado, por favor cadastre um novo CPF o\n");
            system("pause");
            cadConsumidor();
        }
   }

   fclose(cpfCons);



return;
}



//fun��o para travar cadastro de cnpj j� cadastrado
void CNPJduplo(unsigned long long int CNPJ){

    /* sendo uma vers�o simplificada da fun��o que mostra as usinas,
ele s� l� o arquivo e tem uma condicional para denunciar cnpj repetido,
que reinicia a fun��o com uma mensagem de cnpj repetido */
FILE* cnpjCons;
usina Usina;

cnpjCons = fopen("UsinasArq.txt", "rb");

while(fread(&Usina, sizeof(usina), 1, cnpjCons) == 1){

        if(CNPJ == Usina.cnpj){

            printf("\nCNPJ j� cadastrado, por favor cadastre um novo CNJ o\n");
            system("pause");
            fclose(cnpjCons);
            funcCadUsina();
        }
   }

   fclose(cnpjCons);



return;
}



//fun��o para travar cadastro de cpf inv�lido
int CPF(unsigned long long int cpf_completo){

//setando vari�veis
    unsigned long long int validador1, validador2;
    long int cpf_incompleto;
    int dv1, dv2, soma1, soma2, resto;
    int R;

/*c�digo para julgar validade do cpf,
m�todo encontrado no site do governo*/
    cpf_incompleto = cpf_completo / 100;

    soma1 = 2 * (cpf_incompleto % 10);
    soma2 = 3 * (cpf_incompleto % 10);
    cpf_incompleto /= 10;

    soma1 += 3 * (cpf_incompleto % 10);
    soma2 += 4 * (cpf_incompleto % 10);
    cpf_incompleto /= 10;

    soma1 += 4 * (cpf_incompleto % 10);
    soma2 += 5 * (cpf_incompleto % 10);
    cpf_incompleto /= 10;

    soma1 += 5 * (cpf_incompleto % 10);
    soma2 += 6 * (cpf_incompleto % 10);
    cpf_incompleto /= 10;

    soma1 += 6 * (cpf_incompleto % 10);
    soma2 += 7 * (cpf_incompleto % 10);
    cpf_incompleto /= 10;

    soma1 += 7 * (cpf_incompleto % 10);
    soma2 += 8 * (cpf_incompleto % 10);
    cpf_incompleto /= 10;

    soma1 += 8 * (cpf_incompleto % 10);
    soma2 += 9 * (cpf_incompleto % 10);
    cpf_incompleto /= 10;

    soma1 += 9 * (cpf_incompleto % 10);
    soma2 += 10 * (cpf_incompleto % 10);
    cpf_incompleto /= 10;

    soma1 += 10 * (cpf_incompleto % 10);
    soma2 += 11 * (cpf_incompleto % 10);
    cpf_incompleto /= 10;

    resto = soma1 % 11;

    if (resto == 0 || resto == 1)
    {
        dv1 = 0;
    }
    else
    {
        dv1 = 11 - resto;
    }

    soma2 += 2 * dv1;
    resto = soma2 % 11;
    if (resto == 0 || resto == 1)
    {
        dv2 = 0;
    }
    else
    {
        dv2 = 11 - resto;
    }

    validador1 = (cpf_completo / 10) % 10;
    validador2 = (cpf_completo % 10);

    if(validador1 == dv1 && validador2 == dv2){
        R = 1;
    }
    else{
        R = 0;
    }
 fflush(stdin);

//o retorno R � o c�digo para validez, 1 para v�lido e 0 para inv�lido
    return (R);
}



