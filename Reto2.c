#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<math.h>       //para lo de valor absoluto (abs)

#define CELL 8          //Tamaño de celdas del tablero
#define N 9             //para usar índices del 1 al 8

//Registro de jugador leído del archivo binario (el .bin)
typedef struct{
    char cedula[20];
    char clave[20];
}Jugador;

//=====InicializarTablero(tab)=====
void InicializarTablero(char tab[N][N][CELL]){
    int m,n;
    for(m=1;m<=8;m++)
        for(n=1;n<=8;n++)
            strcpy(tab[m][n]," __ ");
}

//=====MostrarTablero(tab)=====
void MostrarTablero(char tab[N][N][CELL]){
    int i,j;
    printf("\n");
    printf("      1   2   3   4   5   6   7   8\n");
    printf("{-{--------{ A J E D R E Z }--------}\n");
    for(i=1;i<=8;i++){
        printf("%d | ",i);
        for(j=1;j<=8;j++)
            printf("%s",tab[i][j]);
        printf("\n");
    }
    printf("{-{---------------------------------}\n");
    printf("\n");
}

//=====Peon=====
void Peon(char tab[N][N][CELL],int i,int j,const char*car_pieza,const char*car_color,int modo_demo,int*ini_arriba,int*ini_abajo,int primer_mov){
    int PM;
    if(modo_demo)
        snprintf(tab[i][j],CELL,"  %s ",car_pieza);
    else
        snprintf(tab[i][j],CELL," %s%s ",car_pieza,car_color);
    PM=8/2; 
    if(primer_mov){
        if(i<=PM){
            *ini_arriba=1;
            *ini_abajo=0;
        }else{
            *ini_arriba=0;
            *ini_abajo=1;
        }
    }
    if(*ini_arriba){
        if(i<8){
            if(strcmp(tab[i+1][j]," __ ")==0)
                strcpy(tab[i+1][j],"  X ");
            else if(strcmp(tab[i+1][j]," PN ")==0||strcmp(tab[i+2][j]," PB ")==0)
                strcpy(tab[i+1][j],"  C ");
            if(primer_mov){
                if(strcmp(tab[i+2][j]," __ ")==0)
                    strcpy(tab[i+2][j],"  X ");
                else if(strcmp(tab[i+2][j]," PN ")==0||strcmp(tab[i+2][j]," PB ")==0)
                    strcpy(tab[i+2][j],"  C ");
            }
            //capturas en diagonal
            if(j>1)
                strcpy(tab[i+1][j-1],"  C ");
            if(j<8)
                strcpy(tab[i+1][j+1],"  C "); 
        }
    }


    if(*ini_abajo){
        if(i>1){
            if(strcmp(tab[i-1][j]," __ ")==0)
                strcpy(tab[i-1][j],"  X ");
            else if(strcmp(tab[i-1][j]," PN ")==0||strcmp(tab[i-1][j]," PB ")==0)
                strcpy(tab[i-1][j],"  C ");
            if(primer_mov){
                if(strcmp(tab[i-2][j]," __ ")==0)
                    strcpy(tab[i-2][j],"  X ");
                else if(strcmp(tab[i-2][j]," PN ")==0||strcmp(tab[i-2][j]," PB ")==0)
                    strcpy(tab[i-2][j],"  C ");
            }
//capturas en diagonal
            if(j>1)
                if(strcmp(tab[i-1][j-1]," __ ")==0)
                    strcpy(tab[i-1][j-1],"  C ");
            if(j<8)
                if(strcmp(tab[i-1][j+1]," __ ")==0)
                    strcpy(tab[i-1][j+1],"  C "); //j+1 en vez de j-1, estaba repetido
        }
    }
}


// +=====Alfil=====
void Alfil(char tab[N][N][CELL],int i,int j,const char*car_pieza,const char*car_color,int modo_demo){
    int m,n;
    if(modo_demo)
        snprintf(tab[i][j],CELL,"  %s ",car_pieza);
    else
        snprintf(tab[i][j],CELL," %s%s ",car_pieza,car_color);
    for(m=1;m<=8;m++){
        for(n=1;n<=8;n++){
            if(abs(m-i)==abs(n-j)){
                if(m!=i||n!=j){ 
                    if(strcmp(tab[m][n]," __ ")==0)
                        strcpy(tab[m][n],"  X ");
                    else if(strcmp(tab[m][n]," PN ")==0||strcmp(tab[m][n]," PB ")==0)
                        strcpy(tab[m][n],"  C ");
                }
            }
        }
    }
}

// =====Torre=====
void Torre(char tab[N][N][CELL],int i,int j,const char*car_pieza,const char*car_color,int modo_demo){
    int m;
    if(modo_demo)
        snprintf(tab[i][j],CELL,"  %s ",car_pieza);
    else
        snprintf(tab[i][j],CELL," %s%s ",car_pieza,car_color);
    for(m=1;m<=8;m++){


        if(m!=i){
            if(strcmp(tab[m][j]," __ ")==0)
                strcpy(tab[m][j],"  X ");
            else if(strcmp(tab[m][j]," PN ")==0||strcmp(tab[m][j]," PB ")==0)
                strcpy(tab[m][j],"  C ");
        }
        if(m!=j){
            if(strcmp(tab[i][m]," __ ")==0)
                strcpy(tab[i][m],"  X ");
            else if(strcmp(tab[i][m]," PN ")==0||strcmp(tab[i][m]," PB ")==0)
                strcpy(tab[i][m],"  C ");
        }
    }
}

//====Caballo====

void Caballo(char tab[N][N][CELL],int i,int j,const char*car_pieza,const char*car_color,int modo_demo){
    int saltoFila[9],saltoCol[9]; 
    int k,m,n;
    if(modo_demo)
        snprintf(tab[i][j],CELL,"  %s ",car_pieza);
    else
        snprintf(tab[i][j],CELL," %s%s ",car_pieza,car_color);
    //Los 8 desplazamientos en L (Maximiliano deidad)
    saltoFila[1]=-2;saltoCol[1]=-1;
    saltoFila[2]=-2;saltoCol[2]=1;
    saltoFila[3]=-1;saltoCol[3]=-2;
    saltoFila[4]=-1;saltoCol[4]=2;
    saltoFila[5]=1;saltoCol[5]=-2;
    saltoFila[6]=1;saltoCol[6]=2;
    saltoFila[7]=2;saltoCol[7]=-1;
    saltoFila[8]=2;saltoCol[8]=1;
    for(k=1;k<=8;k++){
        m=i+saltoFila[k];
        n=j+saltoCol[k];
        if((m>=1)&&(m<=8)&&(n>=1)&&(n<=8)){ //verificando los limites
            if(strcmp(tab[m][n]," __ ")==0)
                strcpy(tab[m][n],"  X ");
            else if(strcmp(tab[m][n]," PN ")==0||strcmp(tab[m][n]," PB ")==0)
                strcpy(tab[m][n],"  C ");
        }
    }
}

//====Dama=====
void Dama(char tab[N][N][CELL],int i,int j,const char*car_pieza,const char*car_color,int modo_demo){
    int m,n;


    if(modo_demo)
        snprintf(tab[i][j],CELL,"  %s ",car_pieza);
    else
        snprintf(tab[i][j],CELL," %s%s ",car_pieza,car_color);
    for(m=1;m<=8;m++){
        for(n=1;n<=8;n++){
            if((m==i||n==j)||(abs(m-i)==abs(n-j))){
                if(m!=i||n!=j){ 
                    if(strcmp(tab[m][n]," __ ")==0)
                        strcpy(tab[m][n],"  X ");
                    else if(strcmp(tab[m][n]," PN ")==0||strcmp(tab[m][n]," PB ")==0)
                        strcpy(tab[m][n],"  C ");
                }
            }
        }
    }
}

//=====Rey=====
void Rey(char tab[N][N][CELL],int i,int j,const char*car_pieza,const char*car_color,int modo_demo){
    int m,n;
    if(modo_demo)
        snprintf(tab[i][j],CELL,"  %s ",car_pieza);
    else
        snprintf(tab[i][j],CELL," %s%s ",car_pieza,car_color);
    for(m=i-1;m<=i+1;m++){
        for(n=j-1;n<=j+1;n++){
           

            if((m!=i||n!=j)&&(m>=1&&m<=8)&&(n>=1&&n<=8)){
                if(strcmp(tab[m][n]," __ ")==0)
                    strcpy(tab[m][n],"  X ");
                else if(strcmp(tab[m][n]," PN ")==0||strcmp(tab[m][n]," PB ")==0)
                    strcpy(tab[m][n],"  C ");
            }
        }
    }
}

//=====Comprobando coordenadas=====

void ComprobarCoordenadas(char tab[N][N][CELL],int*i,int*j,int primer_mov){
    do{
        do{
            printf("Ingrese la fila donde desee colocar a su pieza: ");
            scanf("%d",i);
            if(*i<1||*i>8)
                printf("[ERROR]: Fila invalida. Intente nuevamente.\n");
        }while(*i<1||*i>8); 
        do{
            printf("Ingrese la columna donde desee colocar a su pieza: ");
            scanf("%d",j);
            if(*j<1||*j>8)
                printf("[ERROR]: Columna invalida. Intente nuevamente.\n");
        }while(*j<1||*j>8); 
        if(!primer_mov&&strcmp(tab[*i][*j],"  X ")!=0)
            printf("[ERROR]: Posición colocada no posible.\n");
    }while(!primer_mov&&strcmp(tab[*i][*j],"  X ")!=0);
}

// Leyendo el rango

void LeerRango(const char*mensaje,char minimo,char maximo,const char*error,char*n){
    do{
        printf("%s\n",mensaje);
        scanf(" %c",n); 
        if(*n<minimo||*n>maximo)
            printf("\n%s, debe estar entre %c y %c. Intente nuevamente.\n\n",error,minimo,maximo);
    }while(*n<minimo&&*n>maximo); //Aquí no debería ser "o" en vez de "y"??
}

// =====Nombrando Pieza====
void Nombrar_Pieza(char tab[N][N][CELL],char pieza,char*nomb_pieza,char*car_pieza,int modo_demo){
    if(pieza=='6'&&modo_demo){
        strcpy(nomb_pieza,"Peon");
        strcpy(car_pieza,"P");
    }else{
        switch(pieza){
            case '1':strcpy(nomb_pieza,"Torre");strcpy(car_pieza,"T");break;
            case '2':strcpy(nomb_pieza,"Alfil");strcpy(car_pieza,"A");break;
            case '3':strcpy(nomb_pieza,"Caballo");strcpy(car_pieza,"C");break;
            case '4':strcpy(nomb_pieza,"Dama");strcpy(car_pieza,"D");break;
            case '5':strcpy(nomb_pieza,"Rey");strcpy(car_pieza,"R");break;
        }
    }
}

// ===== Llamando piezas=====
void Llamar_Pieza(char tab[N][N][CELL],char pieza,int i,int j,int modo_demo,char*nomb_pieza,char*car_pieza,char*car_color,int*ini_arriba,int*ini_abajo,int primer_mov){
    Nombrar_Pieza(tab,pieza,nomb_pieza,car_pieza,modo_demo);
    if(pieza=='6'&&modo_demo){
        Peon(tab,i,j,car_pieza,car_color,modo_demo,ini_arriba,ini_abajo,primer_mov);
    }else{
        switch(pieza){
            case '1':Torre(tab,i,j,car_pieza,car_color,modo_demo);break;
            case '2':Alfil(tab,i,j,car_pieza,car_color,modo_demo);break;
            case '3':Caballo(tab,i,j,car_pieza,car_color,modo_demo);break;
            case '4':Dama(tab,i,j,car_pieza,car_color,modo_demo);break;
            case '5':Rey(tab,i,j,car_pieza,car_color,modo_demo);break;
        }
    }
}

//Seleccionando piezas
void SeleccionarPieza(char*pieza,int modo_demo,int*ciclo_mov){
    printf("[-----------] [ PIEZAS DE AJEDREZ ] [-----------]\n");
    printf("1) Torre.\n");
    printf("2) Alfil.\n");
    printf("3) Caballo.\n");
    printf("4) Dama.\n");
    printf("5) Rey.\n");
    if(modo_demo){
        printf("6) Peón.\n");
        printf("7) [ Salir. ]\n");
        LeerRango("Escoja la pieza que desee probar [Ingresando su numero correspondiente.]:",'1','7',"[ERROR]: Opción invalida",pieza);
        if(*pieza=='7')
            *ciclo_mov=0; 
    }else{
        LeerRango("Escoja la pieza que desee probar [Ingresando su numero correspondiente.]:",'1','5',"[ERROR]: Opción invalida",pieza);
    }
}

//Tab
void DemostracionPiezas(char tab[N][N][CELL]){
    char pieza=0,eleccion=0;
    char nomb_pieza[20]="";
    char car_pieza[4]="";
    char car_color[4]="";
    int i=0,j=0;
    int ciclo_mov=1,mostrar_opciones=1,ini_arriba=0,ini_abajo=0,primer_mov=1;
    while(ciclo_mov){
        if(mostrar_opciones)
            SeleccionarPieza(&pieza,1,&ciclo_mov);
        if(ciclo_mov){
            ComprobarCoordenadas(tab,&i,&j,primer_mov);
            mostrar_opciones=0; //no vuelve a mostrar el menú en la misma pieza
            InicializarTablero(tab);
            Llamar_Pieza(tab,pieza,i,j,1,nomb_pieza,car_pieza,car_color,&ini_arriba,&ini_abajo,primer_mov);
            primer_mov=0; //a partir de aquí ya no es el primer movimiento
            MostrarTablero(tab);
            //Menú 
            printf("[-----------] [ ¿Qué desea hacer?] [-----------]\n");
            printf("[1]: Probar otra pieza.\n");
            printf("[2]: Mover la pieza actual a otra posición.\n");
            printf("[3]: Salir.\n");
            LeerRango("Escoja la opción que va a realizar: ",'1','3',"[ERROR]: Opción invalida",&eleccion);
            switch(eleccion){
                case '1':mostrar_opciones=1;primer_mov=1;break; //volver al menú 
                case '3':ciclo_mov=0;break;   //salir del bucle
            }
        }
    }
}

// =====Movimientos básicos=====
void Reto2_MovimientosBasicos(Jugador*reg_jugadores){
    // Abrir archivo de jugadores en modo binario de solo lectura
    FILE*jugadores=fopen("C:/.../Proyecto-Ajedrez-202715/Jugadores.bin","rb");
    if(!jugadores){
        printf("[ERROR]: No se pudo abrir el archivo.\n");
        return;
    }
    char ced_jug[20],clave_jug[20];
    char tab[N][N][CELL]={0}; //Cambios para inicializar mejor
    char pieza=0;
    int verificacion,eof;
    printf("[-----------] [ INICIO DE SESIÓN ] [-----------]\n");
    printf("\n");
    do{
        verificacion=0;
        printf("Ingrese su cedula: ");
        scanf("%19s",ced_jug);
        printf("Ingrese su clave de seguridad: ");
        scanf("%19s",clave_jug);
        rewind(jugadores);
        eof=0;
        while(!eof){
            if(fread(reg_jugadores,sizeof(Jugador),1,jugadores)==1){
                if(strcmp(ced_jug,reg_jugadores->cedula)==0&&strcmp(clave_jug,reg_jugadores->clave)==0)
                    verificacion=1;
            }else{
                eof=1; 
            }
        }
        if(!verificacion)
            printf("[ERROR]: Cedula o clave invalida. Intente nuevamente.\n");
    }while(!verificacion);
    fclose(jugadores);
    DemostracionPiezas(tab);
}

//el main
int main(void){
    Jugador reg_jugadores;     
    Reto2_MovimientosBasicos(&reg_jugadores);
    return 0;
}
