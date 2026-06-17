#include <iostream>
#include <fstream>
#include <vector>
#include <iomanip>
#include <algorithm>
#include <string>
#include <ctime>

using namespace std;

// CORES
#define RESET   "\033[0m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define MAGENTA "\033[35m"
#define CYAN    "\033[36m"
#define BOLD    "\033[1m"

// ESTRUTURA DA TAREFA
struct Tarefa {
    int id;
    string titulo;
    string descricao;
    string prioridade;  // Alta, Média, Baixa
    string dataCriacao;
    bool concluida;
};

// VARIÁVEIS GLOBAIS
vector<Tarefa> tarefas;
int proximoId = 1;
const string ARQUIVO = "tarefas.txt";

// ===== FUNÇÕES AUXILIARES =====

void limparTela() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void pausar() {
    cout << "\n" << CYAN << "Pressione ENTER para continuar..." << RESET;
    cin.ignore();
    cin.get();
}

string obterDataAtual() {
    time_t agora = time(0);
    tm* data = localtime(&agora);
    char buffer[11];
    strftime(buffer, sizeof(buffer), "%d/%m/%Y", data);
    return string(buffer);
}

string obterHoraAtual() {
    time_t agora = time(0);
    tm* data = localtime(&agora);
    char buffer[6];
    strftime(buffer, sizeof(buffer), "%H:%M", data);
    return string(buffer);
}

int encontrarTarefa(int id) {
    for (size_t i = 0; i < tarefas.size(); i++) {
        if (tarefas[i].id == id) return i;
    }
    return -1;
}

// ===== PERSISTÊNCIA =====

void salvarArquivo() {
    ofstream arquivo(ARQUIVO);
    if (!arquivo) return;
    
    for (const auto& t : tarefas) {
        arquivo << t.id << "|" 
                << t.titulo << "|" 
                << t.descricao << "|" 
                << t.prioridade << "|" 
                << t.dataCriacao << "|" 
                << t.concluida << endl;
    }
    arquivo.close();
}

void carregarArquivo() {
    ifstream arquivo(ARQUIVO);
    if (!arquivo) return;
    
    Tarefa t;
    string linha;
    while (getline(arquivo, linha)) {
        size_t pos1 = linha.find('|');
        size_t pos2 = linha.find('|', pos1 + 1);
        size_t pos3 = linha.find('|', pos2 + 1);
        size_t pos4 = linha.find('|', pos3 + 1);
        size_t pos5 = linha.find('|', pos4 + 1);
        
        t.id = stoi(linha.substr(0, pos1));
        t.titulo = linha.substr(pos1 + 1, pos2 - pos1 - 1);
        t.descricao = linha.substr(pos2 + 1, pos3 - pos2 - 1);
        t.prioridade = linha.substr(pos3 + 1, pos4 - pos3 - 1);
        t.dataCriacao = linha.substr(pos4 + 1, pos5 - pos4 - 1);
        t.concluida = (linha.substr(pos5 + 1) == "1");
        
        tarefas.push_back(t);
        if (t.id >= proximoId) proximoId = t.id + 1;
    }
    arquivo.close();
}

// ===== FUNÇÕES DO SISTEMA =====

void mostrarMenu() {
    limparTela();
    cout << BOLD << BLUE << "╔══════════════════════════════════════════════╗" << RESET << endl;
    cout << BOLD << BLUE << "║" << RESET << BOLD << "        SISTEMA DE GERENCIAMENTO DE TAREFAS        " << BOLD << BLUE << "║" << RESET << endl;
    cout << BOLD << BLUE << "╚══════════════════════════════════════════════╝" << RESET << endl;
    cout << endl;
    cout << GREEN << "1." << RESET << " Nova Tarefa" << endl;
    cout << GREEN << "2." << RESET << " Listar Tarefas" << endl;
    cout << GREEN << "3." << RESET << " Ver Detalhes da Tarefa" << endl;
    cout << GREEN << "4." << RESET << " Concluir Tarefa" << endl;
    cout << GREEN << "5." << RESET << " Editar Tarefa" << endl;
    cout << GREEN << "6." << RESET << " Remover Tarefa" << endl;
    cout << GREEN << "7." << RESET << " Filtrar por Prioridade" << endl;
    cout << GREEN << "8." << RESET << " Estatísticas" << endl;
    cout << GREEN << "9." << RESET << " Sair" << endl;
    cout << endl;
    cout << BOLD << "Digite uma opção: " << RESET;
}

void novaTarefa() {
    limparTela();
    cout << BOLD << CYAN << "=== NOVA TAREFA ===" << RESET << endl << endl;
    
    Tarefa nova;
    nova.id = proximoId++;
    nova.dataCriacao = obterDataAtual() + " " + obterHoraAtual();
    nova.concluida = false;
    
    cout << "Título: ";
    cin.ignore();
    getline(cin, nova.titulo);
    
    cout << "Descrição: ";
    getline(cin, nova.descricao);
    
    cout << "Prioridade (1-Alta, 2-Média, 3-Baixa): ";
    int prioridade;
    cin >> prioridade;
    switch(prioridade) {
        case 1: nova.prioridade = "Alta"; break;
        case 2: nova.prioridade = "Média"; break;
        case 3: nova.prioridade = "Baixa"; break;
        default: nova.prioridade = "Média";
    }
    
    tarefas.push_back(nova);
    cout << endl << GREEN << "✓ Tarefa criada com sucesso! (ID: " << nova.id << ")" << RESET << endl;
    pausar();
}

void listarTarefas() {
    limparTela();
    cout << BOLD << CYAN << "=== LISTA DE TAREFAS ===" << RESET << endl << endl;
    
    if (tarefas.empty()) {
        cout << YELLOW << "Nenhuma tarefa cadastrada!" << RESET << endl;
        pausar();
        return;
    }
    
    cout << left << setw(5) << "ID" 
         << setw(25) << "TÍTULO" 
         << setw(12) << "PRIORIDADE" 
         << setw(15) << "DATA" 
         << setw(10) << "STATUS" << endl;
    cout << string(70, '-') << endl;
    
    for (const auto& t : tarefas) {
        string status = t.concluida ? GREEN "✓ CONCLUÍDA" RESET : RED "○ PENDENTE" RESET;
        string prioridade;
        if (t.prioridade == "Alta") prioridade = RED + t.prioridade + RESET;
        else if (t.prioridade == "Média") prioridade = YELLOW + t.prioridade + RESET;
        else prioridade = GREEN + t.prioridade + RESET;
        
        cout << left << setw(5) << t.id 
             << setw(25) << (t.titulo.length() > 22 ? t.titulo.substr(0, 20) + "..." : t.titulo)
             << setw(12) << prioridade
             << setw(15) << t.dataCriacao
             << status << endl;
    }
    
    cout << "\n" << BOLD << "Total: " << tarefas.size() << " tarefas" << RESET << endl;
    cout << "Concluídas: " << count_if(tarefas.begin(), tarefas.end(), [](Tarefa t){ return t.concluida; }) << endl;
    cout << "Pendentes: " << count_if(tarefas.begin(), tarefas.end(), [](Tarefa t){ return !t.concluida; }) << endl;
    pausar();
}

void verDetalhes() {
    limparTela();
    cout << BOLD << CYAN << "=== DETALHES DA TAREFA ===" << RESET << endl << endl;
    
    if (tarefas.empty()) {
        cout << YELLOW << "Nenhuma tarefa cadastrada!" << RESET << endl;
        pausar();
        return;
    }
    
    int id;
    cout << "ID da tarefa: ";
    cin >> id;
    
    int pos = encontrarTarefa(id);
    if (pos == -1) {
        cout << RED << "Tarefa não encontrada!" << RESET << endl;
        pausar();
        return;
    }
    
    Tarefa& t = tarefas[pos];
    cout << BOLD << "ID: " << RESET << t.id << endl;
    cout << BOLD << "Título: " << RESET << t.titulo << endl;
    cout << BOLD << "Descrição: " << RESET << t.descricao << endl;
    cout << BOLD << "Prioridade: " << RESET;
    if (t.prioridade == "Alta") cout << RED;
    else if (t.prioridade == "Média") cout << YELLOW;
    else cout << GREEN;
    cout << t.prioridade << RESET << endl;
    cout << BOLD << "Data de criação: " << RESET << t.dataCriacao << endl;
    cout << BOLD << "Status: " << RESET << (t.concluida ? GREEN "✓ CONCLUÍDA" : RED "○ PENDENTE") << RESET << endl;
    pausar();
}

void concluirTarefa() {
    limparTela();
    cout << BOLD << CYAN << "=== CONCLUIR TAREFA ===" << RESET << endl << endl;
    
    if (tarefas.empty()) {
        cout << YELLOW << "Nenhuma tarefa cadastrada!" << RESET << endl;
        pausar();
        return;
    }
    
    int id;
    cout << "ID da tarefa: ";
    cin >> id;
    
    int pos = encontrarTarefa(id);
    if (pos == -1) {
        cout << RED << "Tarefa não encontrada!" << RESET << endl;
        pausar();
        return;
    }
    
    if (tarefas[pos].concluida) {
        cout << YELLOW << "Esta tarefa já está concluída!" << RESET << endl;
    } else {
        tarefas[pos].concluida = true;
        cout << GREEN << "✓ Tarefa concluída com sucesso! 🎉" << RESET << endl;
    }
    pausar();
}

void editarTarefa() {
    limparTela();
    cout << BOLD << CYAN << "=== EDITAR TAREFA ===" << RESET << endl << endl;
    
    if (tarefas.empty()) {
        cout << YELLOW << "Nenhuma tarefa cadastrada!" << RESET << endl;
        pausar();
        return;
    }
    
    int id;
    cout << "ID da tarefa: ";
    cin >> id;
    
    int pos = encontrarTarefa(id);
    if (pos == -1) {
        cout << RED << "Tarefa não encontrada!" << RESET << endl;
        pausar();
        return;
    }
    
    Tarefa& t = tarefas[pos];
    cout << "\nDeixe em branco para manter o valor atual.\n" << endl;
    
    cin.ignore();
    cout << "Título atual: " << t.titulo << endl;
    cout << "Novo título: ";
    string novo;
    getline(cin, novo);
    if (!novo.empty()) t.titulo = novo;
    
    cout << "Descrição atual: " << t.descricao << endl;
    cout << "Nova descrição: ";
    getline(cin, novo);
    if (!novo.empty()) t.descricao = novo;
    
    cout << "Prioridade atual: " << t.prioridade << endl;
    cout << "Nova prioridade (1-Alta, 2-Média, 3-Baixa): ";
    int prioridade;
    cin >> prioridade;
    if (prioridade >= 1 && prioridade <= 3) {
        switch(prioridade) {
            case 1: t.prioridade = "Alta"; break;
            case 2: t.prioridade = "Média"; break;
            case 3: t.prioridade = "Baixa"; break;
        }
    }
    
    cout << GREEN << "✓ Tarefa atualizada com sucesso!" << RESET << endl;
    pausar();
}

void removerTarefa() {
    limparTela();
    cout << BOLD << CYAN << "=== REMOVER TAREFA ===" << RESET << endl << endl;
    
    if (tarefas.empty()) {
        cout << YELLOW << "Nenhuma tarefa cadastrada!" << RESET << endl;
        pausar();
        return;
    }
    
    int id;
    cout << "ID da tarefa: ";
    cin >> id;
    
    int pos = encontrarTarefa(id);
    if (pos == -1) {
        cout << RED << "Tarefa não encontrada!" << RESET << endl;
        pausar();
        return;
    }
    
    cout << "\nTarefa: " << tarefas[pos].titulo << endl;
    char confirm;
    cout << "Confirmar remoção? (s/n): ";
    cin >> confirm;
    
    if (confirm == 's' || confirm == 'S') {
        tarefas.erase(tarefas.begin() + pos);
        cout << GREEN << "✓ Tarefa removida!" << RESET << endl;
    } else {
        cout << YELLOW << "Operação cancelada!" << RESET << endl;
    }
    pausar();
}

void filtrarPorPrioridade() {
    limparTela();
    cout << BOLD << CYAN << "=== FILTRAR POR PRIORIDADE ===" << RESET << endl << endl;
    
    if (tarefas.empty()) {
        cout << YELLOW << "Nenhuma tarefa cadastrada!" << RESET << endl;
        pausar();
        return;
    }
    
    cout << "1. Alta" << endl;
    cout << "2. Média" << endl;
    cout << "3. Baixa" << endl;
    cout << "Opção: ";
    int opcao;
    cin >> opcao;
    
    string prioridade;
    switch(opcao) {
        case 1: prioridade = "Alta"; break;
        case 2: prioridade = "Média"; break;
        case 3: prioridade = "Baixa"; break;
        default: cout << RED << "Opção inválida!" << RESET << endl; pausar(); return;
    }
    
    cout << "\n" << BOLD << "Tarefas com prioridade " << prioridade << ":" << RESET << endl;
    cout << string(50, '-') << endl;
    
    bool encontrou = false;
    for (const auto& t : tarefas) {
        if (t.prioridade == prioridade) {
            cout << "ID: " << t.id << " | " << t.titulo 
                 << " | " << (t.concluida ? "✓" : "○") << endl;
            encontrou = true;
        }
    }
    
    if (!encontrou) {
        cout << YELLOW << "Nenhuma tarefa com esta prioridade!" << RESET << endl;
    }
    pausar();
}

void estatisticas() {
    limparTela();
    cout << BOLD << CYAN << "=== ESTATÍSTICAS DO SISTEMA ===" << RESET << endl << endl;
    
    if (tarefas.empty()) {
        cout << YELLOW << "Nenhuma tarefa cadastrada!" << RESET << endl;
        pausar();
        return;
    }
    
    int total = tarefas.size();
    int concluidas = 0;
    int alta = 0, media = 0, baixa = 0;
    
    for (const auto& t : tarefas) {
        if (t.concluida) concluidas++;
        if (t.prioridade == "Alta") alta++;
        else if (t.prioridade == "Média") media++;
        else baixa++;
    }
    
    int pendentes = total - concluidas;
    
    cout << BOLD << "📊 RESUMO" << RESET << endl;
    cout << string(30, '-') << endl;
    cout << "Total de tarefas: " << total << endl;
    cout << GREEN << "✓ Concluídas: " << concluidas << RESET << endl;
    cout << RED << "○ Pendentes: " << pendentes << RESET << endl;
    cout << "Taxa de conclusão: " << fixed << setprecision(1) << (total > 0 ? (concluidas * 100.0 / total) : 0) << "%" << endl;
    cout << endl;
    
    cout << BOLD << "📌 POR PRIORIDADE" << RESET << endl;
    cout << string(30, '-') << endl;
    cout << RED << "🔴 Alta: " << alta << RESET << endl;
    cout << YELLOW << "🟡 Média: " << media << RESET << endl;
    cout << GREEN << "🟢 Baixa: " << baixa << RESET << endl;
    cout << endl;
    
    cout << BOLD << "📈 PRODUTIVIDADE" << RESET << endl;
    cout << string(30, '-') << endl;
    cout << "Tarefas por dia: ";
    if (total > 0) {
        cout << fixed << setprecision(1) << (total / 30.0) << " (média)" << endl;
    } else {
        cout << "0" << endl;
    }
    
    pausar();
}

// ===== MAIN =====

int main() {
    carregarArquivo();
    int opcao;
    
    cout << BOLD << GREEN << "Bem-vindo ao Sistema de Tarefas!" << RESET << endl;
    cout << "Carregadas " << tarefas.size() << " tarefas." << endl;
    pausar();
    
    do {
        mostrarMenu();
        cin >> opcao;
        
        switch (opcao) {
            case 1: novaTarefa(); break;
            case 2: listarTarefas(); break;
            case 3: verDetalhes(); break;
            case 4: concluirTarefa(); break;
            case 5: editarTarefa(); break;
            case 6: removerTarefa(); break;
            case 7: filtrarPorPrioridade(); break;
            case 8: estatisticas(); break;
            case 9:
                salvarArquivo();
                cout << GREEN << "\n✓ Dados salvos!" << RESET << endl;
                cout << BOLD << "Saindo do sistema..." << RESET << endl;
                break;
            default:
                cout << RED << "\nOpção inválida!" << RESET << endl;
                pausar();
        }
    } while (opcao != 9);
    
    return 0;
}