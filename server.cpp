
#include <iostream>
#include <string>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

using namespace std;

int main() {

    // 1. Create socket
    int serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    if (serverSocket < 0) {
        cout << "Socket creation failed!" << endl;
        return 1;
    }

    // Reuse port
    int opt = 1;
    setsockopt(serverSocket, SOL_SOCKET, SO_REUSEADDR,
               &opt, sizeof(opt));

    // 2. Server address
    sockaddr_in server;

    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

    // 3. Bind socket
    if (::bind(serverSocket, (sockaddr*)&server,
             sizeof(server)) < 0) {
        cout << "Bind failed!" << endl;
        close(serverSocket);
        return 1;
    }

    // 4. Listen
    listen(serverSocket, 5);

    cout << "Server running at http://localhost:8080"
         << endl;

    while (true) {

        // 5. Accept client
        int clientSocket = accept(serverSocket, NULL, NULL);

        if (clientSocket < 0) {
            continue;
        }

        // 6. Receive request
        char buffer[1024] = {0};

        recv(clientSocket, buffer, sizeof(buffer) - 1, 0);

        cout << "Request received:" << endl;
        cout << buffer << endl;

        // 7. HTTP response
        // string body="";

        // for(int i=0;i<20;i++){
        //     body+=to_string(i)+" ";
        // }

        // string response =
        //     "HTTP/1.1 200 OK\r\n"
        //     "Content-Type: text/plain\r\n"
        //     "Content-Length: "+ to_string(body.size()) +"\r\n"
        //     "Connection: close\r\n"
        //     "\r\n"
        //     +body;

        // string body=
        //     "Hello\r\n"
        //     "My name is C++\r\n"
        //     "I am learning Systems Programming\r\n";

        string body=R"HTML(
        <!DOCTYPE html>
        <html>
        <body>
            <h2>Hello</h2>
            <button onclick="sayBye()">Counter</button>
            <h3 id="a"> </h3>
        
        <script>
            const b=document.getElementById("a");
            let i=1;
            function sayBye(){
                b.textContent=i++;
            }
        </script>
        </body>
        </html>
        )HTML";

        string response=
            "HTTP/1.1 200 OK\r\n"
            "Content-Type: text/html; charset=utf-8\r\n"
            "Content-Length: "+ to_string(body.size())+"\r\n"
            "Connection: close\r\n"
            "\r\n"
            +body;

        // 8. Send response
        send(clientSocket, response.c_str(),
             response.size(), 0);

        // 9. Close client connection
        close(clientSocket);
    }

    close(serverSocket);

    return 0;
}
