//********************************************************************************************************
// 
// Nombre:             Donnovan Alfredo Ramírez Rodriguez
// Matricula:          A01795652
// Fecha:              01-01-2026
// Nombre:             SumaArreglosOMP.cpp 
// Materia:            Cloud Computing
// 
//********************************************************************************************************
//
// 
//                                     USO DE LA LIBRERIA OMP
// 
// 
//********************************************************************************************************


// Agregamos las librerias que vamos a utilizar 

#include <iostream>
#include <vector>
#include <random>
#include <omp.h>


int main()
{
    //************************************************************
    // VERIFICAMOS EL FUNCIONAMIENTO DE LA LIBRERIA OpenMP
    //************************************************************

    std::cout << "********************************************\n";
    std::cout << "Verificando la ejecucion de la libreria OpenMP\n\n";
    std::cout << "********************************************\n\n";

    #ifdef _OPENMP
        std::cout << "OMP ACTIVO Y FUNCIONANDO" << std::endl;
    #endif

    std::cout << "\n********************* OBJETIVO PRINCIPAL*********************\n";
    std::cout << "\nSumatoria de los elementos de los arreglos [A] mas [B] en forma SECUENCIAL y en forma PARALELA\n\n";
    std::cout << "\nARREGLO [R] = ARREGLO [A] + ARREGLO [B]\n\n";
    std::cout << "\n****************************************************\n";

    //************************************************************
    // Solicitud de Ingreso de Datos
    //************************************************************

    int n; //Numero de elementos del arreglo el cual sera solicitado al usuario

    std::cout << "\n\nIngrese el numero de elementos de los arreglos: ";
    std::cin >> n;

    if (n <= 0)
    {
        std::cout << "El numero de elementos del arreglo DEBE ser siempre mayor a CERO\n\n";
        return 1;
    }

    //************************************************************
    // Creación inicial de los arreglos 
    //************************************************************
    std::vector<int> A(n), B(n), R_par(n), R_seq(n);

    //Ingresamos datos a  los arreglos de forma aleatoria con numeros
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> dist(0, 100);

    for (int i = 0; i < n; i++)
    {
        A[i] = dist(gen);
        B[i] = dist(gen);
    }

    //************************************************************
    // PROCESAMIENTO EN FORMA SECUENCIAL
    //************************************************************

    double t0_seq = omp_get_wtime();
    for (int i = 0; i < n; i++) {
        R_seq[i] = A[i] + B[i];
    }
    double t1_seq = omp_get_wtime();
    double tiempo_secuencial = t1_seq - t0_seq;


    //************************************************************
    // PROCESAMIENTO DE FORMA PARALELO 
    //************************************************************

    std::cout << "\n****** INICIO DE PROGRAMACION PARALELA *************\n";

    //Sumamos los valores de los arreglos con openMP
    double t0_par = omp_get_wtime(); //----------------------- Comenzamos a cronometrar para ver el tiempo que se tarda en la ejecución

    #pragma omp parallel
    {
        #pragma omp single
        std::cout << "\nThreads realmente usados: " << omp_get_num_threads() << "\n\n";

        #pragma omp critical
        std::cout << "****** -> Estoy dentro del hilo: " << omp_get_thread_num() << "\n";

        #pragma omp for
        for (int i = 0; i < n; i++)
        {
            R_par[i] = A[i] + B[i];

        }

    }

    double t1_par = omp_get_wtime(); //----------------------- Tiempo final de ejecución
    double tiempo_paralelo = t1_par - t0_par;

    //*************************************************************
    // IMPRESIÓN DE LA SUMATORIA DE ARREGLOS 
    //*************************************************************

     //Mostramos algunos de los resultados para validar correctamente la sumatoria de arreglos
    int mostrar = (n < 10) ? n : 10;
    std::cout << "\nSumatoria de los primeros " << mostrar << " elementos de los arreglos:\n\n";

    for (int i = 0; i < mostrar; i++)
    {
        std::cout << " Indice =" << i
            << " A =" << A[i]
            << " B =" << B[i]
            << " R =" << R_par[i] << "\n";
    }

    //*************************************************************
    // VALIDACIÓN DE LAS OPERACIONES 
    //*************************************************************

    //Validamos que se haya realizado correctamente la operación, con esto garantizamos que el PARALELISMO no corrompio la logica
    //Esta parte no se hace en paralelo por que el costo es pequeno comparado con el calculo principal

    bool correcto = true;
    for (int i = 0; i < n; i++)
    {
        if (R_par[i] != A[i] + B[i]) {
            correcto = false;
            std::cout << "\nError en la posicion " << i << "\n";
            break;
        }
    }

    //*************************************************************
    // SPEEDUP
    //*************************************************************

    double speedup = tiempo_secuencial / tiempo_paralelo;

    std::cout << "\n********************* RESULTADOS *********************\n\n";
    std::cout << "** Tiempo que demoro en ejecutarlo en forma secuencial: " << tiempo_secuencial << " s\n";
    std::cout << "** Tiempo que demoro en ejecutarlo en forma paralela:   " << tiempo_paralelo << " s\n";
    std::cout << "** Speedup:           " << speedup << " fue x veces mas rapido el procesamiento paralelo que el procesamiento secuencial\n";
    std::cout << "** Validacion:        "
        << (correcto ? "OK" : "FAIL") << "\n";

    return 0;
}

// Ejecutar programa: Ctrl + F5 o menú Depurar > Iniciar sin depurar
// Depurar programa: F5 o menú Depurar > Iniciar depuración

// Sugerencias para primeros pasos: 1. Use la ventana del Explorador de soluciones para agregar y administrar archivos
//   2. Use la ventana de Team Explorer para conectar con el control de código fuente
//   3. Use la ventana de salida para ver la salida de compilación y otros mensajes
//   4. Use la ventana Lista de errores para ver los errores
//   5. Vaya a Proyecto > Agregar nuevo elemento para crear nuevos archivos de código, o a Proyecto > Agregar elemento existente para agregar archivos de código existentes al proyecto
//   6. En el futuro, para volver a abrir este proyecto, vaya a Archivo > Abrir > Proyecto y seleccione el archivo .sln
