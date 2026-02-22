#include <iostream>
#include <string>
#include <chrono>
#include <thread>
#include <cctype>
#include <clocale>

using namespace std;

VerificaSenha();

int main(){

setlocale(LC_ALL, "pt_BR.UTF-8");    
string senhaUsuario;

cout << "Digite sua senha:" << endl;
 getline(cin, senhaUsuario)   
 
    VerificaSenha(senhaUsuario);

}

void VerificaSenha(string senha){

 int score = 0;
 
 int comprimento = senha.length();
 bool TemMaiuscula = false;
 bool TemMinuscula = false;
 bool TemNumero = false;
 bool TemCharEspecial = false;    
 
    while(true){   
 
     if(sizeof(senha) == 0){
        cout << "Senha inválida" << endl;
        continue;

        this_thread::sleep_for(chrono::seconds(1));

    }else{
        break;
    }
}
    
         for(char c : senha){
        if(isupper(c)) TemMaiuscula = true;
        else if(islower(c)) TemMinuscula = true;
        else if(isdigit(c)) TemNumero = true;
        else TemCharEspecial = true;
    }
    
    if(comprimento >= 8) score++;
    if(TemMaiuscula && TemMinuscula) score++;
    if(TemNumero) score++;
    if(TemCharEspecial) score++;


cout << "\n--- Resultado da Analise---" << endl;

if(score <= 1){
    cout << "Sua senha é fraca" << endl;
}else if(score <= 3){
    cout << "Sua senha é mediana" << endl;
}else{
    cout << "Sua senha é forte" << endl;
}

cout << "\n---Dicas para melhorar---" << endl;

    if(comprimento < 8) cout << "-Use ao menos 8 caracteres." << endl;
    if(!TemMaiuscula) cout << "-Adicione letras Maiusculas." << endl;
    if(!TemMinuscula) cout << "-Adicione letras minusculas." << endl;
    if(!TemNumero) cout << "-Adicione numeros(0-9)." << endl;
    if(!TemCharEspecial) cout << "-Adicione caracteres especiais (ex: @,#,$,%)" << endl;
}



