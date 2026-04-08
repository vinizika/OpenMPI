#include <mpi.h>      // Biblioteca principal do MPI
#include <stdio.h>    // Biblioteca para entrada e saída (printf)
#include <stdlib.h>   // Biblioteca para alocação dinâmica de memória (malloc, free)
#include <unistd.h>   // Biblioteca usada aqui para a função sleep()

int main(int argc, char** argv) {
    int rank, size;               // rank = identificador do processo atual | size = total de processos
    int *array_local, *array;     // array = array completo | array_local = parte do array recebida por cada processo
    int soma_local, soma;         // soma_local = soma da parte local | soma = soma total final
    int tamanho = 5;              // tamanho total do array
    int tamanho_local;            // quantidade de elementos que cada processo receberá

    MPI_Init(&argc, &argv);       // Inicializa o ambiente MPI

    MPI_Comm_rank(MPI_COMM_WORLD, &rank); // Descobre o rank (id) do processo atual
    MPI_Comm_size(MPI_COMM_WORLD, &size); // Descobre quantos processos estão executando

    tamanho_local = tamanho / size; // Divide o array igualmente entre os processos

    // Aloca memória para o pedaço do array que cada processo irá receber
    array_local = (int*)malloc(tamanho_local * sizeof(int));

    // Apenas o processo de rank 0 cria e preenche o array completo
    if (rank == 0) {
        array = (int*)malloc(tamanho * sizeof(int)); // Aloca memória para o array completo

        printf("Array: ");
        for (int i = 0; i < tamanho; i++) {
            array[i] = i + 1;     // Preenche o array com valores de 1 até 8
            printf("%d ", array[i]); // Exibe os elementos do array original
        }
        printf("\n");
    }

    // Distribui partes do array do processo 0 para todos os processos
    MPI_Scatter(
        array,              // array de origem (somente no rank 0)
        tamanho_local,      // quantidade de elementos enviados para cada processo
        MPI_INT,            // tipo dos dados enviados
        array_local,        // buffer que receberá os dados localmente
        tamanho_local,      // quantidade de elementos recebidos
        MPI_INT,            // tipo dos dados recebidos
        0,                  // rank do processo raiz (quem distribui)
        MPI_COMM_WORLD      // comunicador com todos os processos
    );

    soma_local = 0; // Inicializa a soma local

    // Exibe os dados recebidos por cada processo e calcula sua soma local
    printf("Array recebido pelo rank %2d: ", rank);
    for (int i = 0; i < tamanho_local; i++) {
        printf("%3d ", array_local[i]);   // Mostra cada valor recebido
        soma_local += array_local[i];     // Soma os valores recebidos
    }
    printf("-- soma local: %4d\n", soma_local);

    // Reduz todas as somas locais em uma soma total, enviada ao processo 0
    MPI_Reduce(
        &soma_local,        // valor local de cada processo
        &soma,              // variável que armazenará o resultado final no rank 0
        1,                  // quantidade de valores a reduzir
        MPI_INT,            // tipo do dado
        MPI_SUM,            // operação de redução: soma
        0,                  // rank do processo que receberá o resultado final
        MPI_COMM_WORLD      // comunicador com todos os processos
    );

    // Apenas o processo 0 exibe a soma final
    if (rank == 0) {
        sleep(1); // Pequena pausa para melhorar a organização visual da saída

        printf("Soma do array: %d\n", soma); // Exibe a soma calculada pelos processos
        printf("Valor esperado: %d\n", tamanho * (tamanho + 1) / 2); // Exibe o valor esperado da soma
        free(array); // Libera a memória do array completo
    }

    free(array_local); // Libera a memória do array local de cada processo

    MPI_Finalize(); // Encerra o ambiente MPI
}