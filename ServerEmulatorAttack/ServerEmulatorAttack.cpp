#include <iostream>
#include <string>
#include <windows.h>

using namespace std;



struct Host
{
    string hostname = "Default";
    string ip_address = "0.0.0.0"; 
    int port = 0;
    bool has_vulnerability = false;
};


struct Vuln
{
    string nameVuln;
    int portVul;
};


void SecurityPatch(Host* h)
{
    if (h->has_vulnerability)
    {
        h->has_vulnerability = false;
        cout << "[+] PATCHED: Sicurezza Ripristinata su: " << h->hostname << " (" << h->ip_address << ") " << endl;
    }
}


void ScanningAuto(int num_host, Host* subnet)
{
    for (int i = 0; i < num_host; i++)
    {
        Sleep(300);
        
        cout << "Scansione: " << subnet[i].hostname << " [" << subnet[i].ip_address << "]..." << endl;
        
        if (subnet[i].has_vulnerability)
        {
            cout << "[!] Vulnerabilita' Rilevata!" << endl;
            
            SecurityPatch(&subnet[i]);
        } else
        {
            cout << "[i] Sistema Protetto!" << endl;
        }
        
        cout << "\n";
    }
}


void ScanningIPManual(int num_host, Host* subnet)
{
    string ip_input;
    bool trovato = false;
    cout << "\nInserisci IP del dispositivo: "<< endl;
    cout << "> "; 
    cin >> ip_input;
    
    cout << "\nRicerca in corso per " << ip_input << "..." << endl;
    Sleep(500);
    
    for (int i = 0; i < num_host; i++)
    {
        if (subnet[i].ip_address == ip_input)
        {
            trovato = true;
            cout << "[!] Host Trovato: " << subnet[i].hostname << endl;
            
            SecurityPatch(&subnet[i]);
        }
    }
    
    if (!trovato)
    {
        cout << "[!] Errore: L'indirizzo IP " << ip_input << " non appartiene a questa sottorete!" << endl;
    }
}


void ScanningPORTManual(int num_host, Host* subnet, Vuln* vuln, int num_port)
{
    int port_input;
    bool trovato = false;
    cout << "\nInserisci la PORT del dispositivo: "<< endl;
    cout << "> "; 
    cin >> port_input;
    
    cout << "\nRicerca in corso per " << port_input << "..." << endl;
    Sleep(500);
    
    for (int i = 0; i < num_host; i++)
    {
        if (subnet[i].port == port_input)
        {
            trovato = true;
            cout << "[!] Port Trovato: " << subnet[i].port << endl;
            
            for (int j = 0; j < num_port; j++)
            {
                if (port_input == vuln[j].portVul)
                {
                    cout << "Tipo vulnerabilita': " << vuln->nameVuln << endl;
                }
            }
            
            Sleep(300);
            
            SecurityPatch(&subnet[i]);
        }
    }
    
    if (!trovato)
    {
        cout << "[!] Errore: La PORTA: " << port_input << " non appartiene a questa sottorete!" << endl;
    }
}


void Banner()
{
    cout << "\n";
    cout << "|Pannello Amministrativo|" << endl;
    cout << "|-----------------------|" << endl;
    cout << "|Created By: Vincenzo   |" << endl;
    cout << "\n";
}


int main(int argc, char* argv[])
{
    int scelta = -1;
    Host subnet[] = {
        {"Web-Server", "19.102.192.98", 8080, true},
        {"DB-Server", "192.168.110.110", 1433, true},
        {"Mail-Server", "29.10.187.46", 25, false},
        {"Apache-Server", "83.13.117.86", 8080, true},
        {"Gateway", "192.168.1.1",NULL, false}
    };
    
    Vuln vuln[] = {
        {"ReverseHTTP", 8080},
        {"ReverseTCP", 443},
        {"Backdoor", 1433}
    };
    
    
    int num_host = sizeof(subnet) / sizeof(subnet[0]);
    int num_port = sizeof(vuln) / sizeof(vuln[0]);
    
    
    while (scelta != 0)
    {
        
        Banner();
        
        cout << "\n Cosa scegli di fare? " << endl;
        cout << "\n [1]: Scansione Automatica" << endl;
        cout << "\n [2]: Scansione Manuale per IP" << endl;
        cout << "\n [3]: Scansione Manuale per PORT" << endl;
        cout << "\n [0]: Termina il programma" << endl;
        cout << "\n > ";
        cin >> scelta;
        
        if (scelta == 1)
        {
            cout << "Dettagli: " << endl;
        
            for (int i = 0; i < num_host; i++)
            {
                cout << "    " << subnet[i].hostname << " | IP: " << subnet[i].ip_address << "\n";
            }
        
            cout << endl;
            cout << "Analisi di " << num_host << " dispositivi in corso...\n" << endl;
            cout << endl;
        
        
            ScanningAuto(num_host, subnet);
        
            cout << "Scansione Completata." << endl;
        } else if (scelta == 2)
        {
            ScanningIPManual(num_host, subnet);
        }else if (scelta == 3)
        {
            ScanningPORTManual(num_host, subnet, vuln, num_port);
        }
        else if (scelta == 0)
        {
            cout << "Uscita dal Tool in corso..." << endl;
            Sleep(800);
            system("exit");
        } else 
        {
            cout << "Nessuna selezione" << endl;
            Sleep(600);
            system("cls");
        }
    }
    
    
    
    system("pause");
    
    
    return 0;
}
