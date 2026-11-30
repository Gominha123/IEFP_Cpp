#include <iostream>
#include <string>
#include <string.h>

using namespace std;

//tipificação de struct para lista ligada
struct No
{
	int valor;//a lista será ordenada por aqui
	string nome; //item genérico; podia ser preço, idade, nome, etc...
	struct No* seguinte; //membro para apontador
};

No* CABECA = NULL; //o primeiro da lista ou head (cabeça)
No* CAUDA = NULL; //o último ou tail (cauda)

// Lista a Lista Ligada começando pela CABECA
void Listar()
{
	// Se a lista estiver vazia, indica que está vazia
	if (CABECA == nullptr)
	{
		cout << "Lista vazia";
		return;
	}
	// Percorre a Lista Ligada até ao fim e escreve cada um dos nós
	No* atual = CABECA;
	while (atual != nullptr)
	{
		cout << (*atual).valor << " - " << (*atual).nome << endl;
		atual = (*atual).seguinte;
	}
}

void RemoverListaCompleta()
{
	// Caso esteja vaiza, não existe nada para remover
	if (CABECA == nullptr)
	{
		cout << "Lista vazia";
		return;
	}
	No* anterior = CABECA;
	No* atual = (*anterior).seguinte;

	// Percorre toda a lista e elimina todos os elementos
	while (atual != NULL)
	{
		delete anterior;
		anterior = atual;
		atual = (*anterior).seguinte;
	}
	CABECA = NULL;
	CAUDA = NULL;
}

void RemoverNo(int condicao)
{
	No* anterior = CABECA;
	No* atual = (*anterior).seguinte;

	// Caso esteja vaiza, não existe nada para remover
	if (CABECA == NULL)
	{
		cout << "Lista vazia";
		return;
	}

	// Se a cabeça for o valor a remover, remove antes de percorrer a lista
	if ((*CABECA).valor == condicao)
	{
		delete anterior;
		CABECA = atual;
		return;
	}
	// Percorre o resto da lista até ao fim ou até encontrar o nó pretendido
	while (atual != NULL)
	{
		if ((*atual).valor == condicao)
		{
			(*anterior).seguinte = (*atual).seguinte;
			delete atual;
			return;
		}
		anterior = atual;
		atual = (*atual).seguinte;
	}
}

No* CopiarLista()
{
	No* head = NULL;
	No* tail = NULL;

	No* atual = CABECA;
	No* aux = new No;

	while (atual != NULL)
	{
		No* novo = new No{ (*atual).valor, (*atual).nome, nullptr };

		if (head == NULL)
		{
			head = novo;
			aux = head;
		}
		else
		{
			(*aux).seguinte = novo;
			aux = (*aux).seguinte;
		}
		atual = (*atual).seguinte;
		if (atual == NULL)
		{
			tail = novo;
		}
	}
	return head;
}

void InserirPrimeiro(No* novo)
{
	if (CABECA == NULL)
	{
		CABECA = novo;
		return;
	}

	No* atual = CABECA;

	(*novo).seguinte = atual;
	CABECA = novo;
}

////////////////////
void InverterLista()
{
	if (CABECA == NULL)
	{
		cout << "Lista vazia";
		return;
	}

	No* copia = CopiarLista();
	No* atual = copia;
	while (atual != NULL)
	{
		InserirPrimeiro(atual);
		atual = (*atual).seguinte;
	}
}

void TrocaNos(int condicao1, int condicao2)
{
	// Lista vazia
	if (CABECA == NULL)
	{
		cout << "Lista vazia";
		return;
	}

	No* atual = NULL;
	No* no1 = NULL;
	No* no2 = NULL;
	No* ant1 = NULL;
	No* ant2 = NULL;
	No* anterior = NULL;
	No* aux = NULL;

	// Se a cabeça for um dos nós a trocar
	if (((*CABECA).valor == condicao1) || ((*CABECA).valor == condicao2))
	{
		no1 = CABECA;
	}

	anterior = CABECA;
	atual = (*anterior).seguinte;

	// Atribuir os nós a trocar
	while (atual != NULL)
	{
		// Se o no1 não tiver nada, ao encontrar um no válido
		if (no1 == NULL)
		{
			if ((*atual).valor == condicao1 || (*atual).valor == condicao2)
			{
				ant1 = anterior;
				no1 = atual;
			}
		}
		else
		{
			if ((*atual).valor == condicao1 || (*atual).valor == condicao2)
			{
				ant2 = anterior;
				no2 = atual;
			}
		}
		anterior = atual;
		atual = (*atual).seguinte;
	}

	// Caso o no2 não tenha sido atribuido, não faz a troca
	if (no2 == NULL)
	{
		cout << "Condicoes invalidas" << endl;
		return;
	}

	// Troca caso o no1 seja a cabeca
	if (no1 == CABECA)
	{
		aux = (*no2).seguinte;
		(*no2).seguinte = (*no1).seguinte;
		(*no1).seguinte = aux;
		(*ant2).seguinte = no1;
		CABECA = no2;
	}
	// Se os nós forem consecutivos, troca apenas os nós
	else if ((*no1).seguinte == no2)
	{
		(*ant1).seguinte = no2;
		aux = (*no2).seguinte;
		(*no2).seguinte = no1;
		(*no1).seguinte = aux;
	}
	// caso normal de troca
	else
	{
		(*ant1).seguinte = no2;
		aux = (*no2).seguinte;
		(*no2).seguinte = (*no1).seguinte;
		(*ant2).seguinte = no1;
		(*no1).seguinte = aux;
	}
	// Se o no2 for a cauda inicialmente, atribui a CAUDA o novo ultimo elemento
	if (no2 == CAUDA)
	{
		CAUDA = no1;
	}
}

// Cria um novo nó
No* CriarNo(int valor, string nome)
{
	No* no = new No{ valor, nome, nullptr };
	return no;
}

void InserirOrdenado(No* novo)
{
	No* atual;
	// Se a lista estiver vazia, o novo nó passa a ser a cabeca
	if (CABECA == NULL)
	{
		CABECA = novo;
		return;
	}
	atual = CABECA;
	// Se o valor do novo nó for menor que o valor do primeiro nó, o novo passa a ser a cabeça
	if ((*atual).valor > (*novo).valor)
	{
		(*novo).seguinte = atual;
		CABECA = novo;
		return;
	}

	while (atual != NULL)
	{
		// Se não houver mais nós, o novo passa a ser a Cauda(útlimo)
		if ((*atual).seguinte == NULL)
		{
			(*atual).seguinte = novo;
			CAUDA = novo;
			return;
		}
		// Se o valor do novo nó for maior que o atual e menor que o seguinte, insere no meio dos dois
		if (((*atual).valor < (*novo).valor) && (*(*atual).seguinte).valor > (*novo).valor)
		{
			(*novo).seguinte = (*atual).seguinte;
			(*atual).seguinte = novo;
			return;
		}
		// Passa para o próximo nó
		atual = (*atual).seguinte;
	}
}

int GetInput()
{
	int op;
	cout << "Insira o valor: ";
	cin >> op;
	return op;
}

int main()
{

	//dados genéricos para o programa:
	char op;
	do
	{
		cout << "\n\nLISTA LIGADA-EXERCICIO DIDATICO (TRABALHO COOPERATIVO) \n";
		cout << "[1:listar]\n"
			<< "[a:limpa lista][b:init lista com 3 nos]\n"
			<< "[2:insere primeiro][3:insere no fim][4:insere ao meio][5:INSERE(completo)]" << "\n"
			<< "[6:remove cabeca][7:remove cauda][8:remove ao meio][9:REMOVE (completo)]\n"
			<< "[c:lista ordenada ? (sim / nao)][d:ordena lista][e:conta nos]\n"
			<< "[f:ler 2 nums; trocar os nos][g:inverter a lista] [H: ler isto, por favor] [k:sizeof da struct] \n"
			<< "[Y:apaga ate primeiro par] [y:elimina repetido...se...]"
			<< "\n[0:SAIR]\n"
			<< "Op?";
		cin >> op;//MENU
		switch (op)
		{
		case 'Y':

			break;


		case'y':



			break;



			// --------------------------------------------------------------------------------------------------------------------- 1:LISTAR
		case '1':
			Listar();
			break;



			// --------------------------------------------------------------------------------------------------------------------- 2:INSERE PRIMEIRO
		case '2':
			break;
			// --------------------------------------------------------------------------------------------------------------------- 3:INSERE NO FIM
		case '3':

			break;
			// --------------------------------------------------------------------------------------------------------------------- 4:INSERE AO MEIO
		case '4':

			break;
			// --------------------------------------------------------------------------- 5:INSERE COMPLETO
		case '5':
			InserirOrdenado(CriarNo(11, "Filipe"));
			InserirOrdenado(CriarNo(9, "Gonçalo"));
			InserirOrdenado(CriarNo(10, "Miguel"));
			InserirOrdenado(CriarNo(12, "Barbara"));
			break;

			break;
			// ------------------------------------------- 6:REMOVE CABEÇA
		case '6':

			break;
			// ------------------------------------------- 7:REMOVE CAUDA
		case '7':

			break;
			// -------------------------------------------- 8:REMOVE AO MEIO
		case '8':

			break;
			// --------------------------------------------------------------------------------------------------------------------- 9:REMOVE COMPLETO
		case '9':
			RemoverNo(GetInput());
			break;
			// --------------------------------------------------------------------------------------------------------------------- a:LIMPA LISTA
		case 'a':
			RemoverListaCompleta();
			break;

			// --------------------------------------------------------------------------------------------------------------------- b:INICIALIZA COM 3 NÓS "fixos"
		case 'b':
			/*No* um = CriarNo(1, "Primeiro Criado");
			No* dois = CriarNo(2, "Segundo Criado");
			No* tres = CriarNo(3, "Terceiro Criado");
			(*um).seguinte = dois;
			(*dois).seguinte = tres;*/

			break;
			// --------------------------------------------------------------------------------------------------------------------- c:LISTA ORDENADA? SIM/NÃO
		case 'c':

			break;
			// --------------------------------------------------------------------------------------------------------------------- d:ORDENA LISTA
		case 'd':

			break;
			// --------------------------------------------------------------------------------------------------------------------- e:CONTA NÓS
		case 'e':

			break;
			// --------------------------------------------------------------------------------------------------------------------- f:LER 2 NUMS; EXISTEM? TROCAR NÓS
		case 'f':
			TrocaNos(GetInput(), GetInput());
			break;
			// --------------------------------------------------------------------------------------------------------------------- g:INVERTER A LISTA
		case 'g':
			InverterLista();
			break;
			// --------------------------------------------------------------------------------------------------------------------- H:INVERTER A LISTA
		case 'H':
			cout << "fazer algoritmos!...";
			break;
			// --------------------------------------------------------------------------------------------------------------------- 0:SAIR
		case 'k':

			break;

		case '0':

			break;
			// --------------------------------------------------------------------------------------------------------------------- DEFAULT
		default:
			cout << "\7"; //beep do sistema
			break;
		}
	} while (op != '0');
}




