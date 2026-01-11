//***************************************************************************
//
// Program example for labs in subject Operating Systems
//
// Petr Olivka, Dept. of Computer Science, petr.olivka@vsb.cz, 2017
//
// Example of socket server.
//
// This program is example of socket server and it allows to connect and serve
// the only one client.
// The mandatory argument of program is port number for listening.
//
//***************************************************************************

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>
#include <stdarg.h>
#include <poll.h>
#include <sys/socket.h>
#include <sys/param.h>
#include <sys/time.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <errno.h>
#include <pthread.h>
#include<semaphore.h>

#define STR_CLOSE   "close"
#define STR_QUIT    "quit"

sem_t *player1 , *player2 ;



//***************************************************************************
// log messages

#define LOG_ERROR               0       // errors
#define LOG_INFO                1       // information and notifications
#define LOG_DEBUG               2       // debug messages

typedef struct {
    int sock;
    int client_number;
}client_t;

// debug flag
int g_debug = LOG_INFO;

void log_msg( int t_log_level, const char *t_form, ... )
{
    const char *out_fmt[] = {
            "ERR: (%d-%s) %s\n",
            "INF: %s\n",
            "DEB: %s\n" };

    if ( t_log_level && t_log_level > g_debug ) return;

    char l_buf[ 1024 ];
    va_list l_arg;
    va_start( l_arg, t_form );
    vsprintf( l_buf, t_form, l_arg );
    va_end( l_arg );

    switch ( t_log_level )
    {
    case LOG_INFO:
    case LOG_DEBUG:
        fprintf( stdout, out_fmt[ t_log_level ], l_buf );
        break;

    case LOG_ERROR:
        fprintf( stderr, out_fmt[ t_log_level ], errno, strerror( errno ), l_buf );
        break;
    }
}
    int concted_clients = 0;
    char list_of_clinet[10];

//***************************************************************************
// help

void help( int t_narg, char **t_args )
{
    if ( t_narg <= 1 || !strcmp( t_args[ 1 ], "-h" ) )
    {
        printf(
            "\n"
            "  Socket server example.\n"
            "\n"
            "  Use: %s [-h -d] port_number\n"
            "\n"
            "    -d  debug mode \n"
            "    -h  this help\n"
            "\n", t_args[ 0 ] );

        exit( 0 );
    }

    if ( !strcmp( t_args[ 1 ], "-d" ) )
        g_debug = LOG_DEBUG;
}
char map[6][6];

void send_to_all(char * map)
{
    
    for (int i =1; i<= concted_clients ; i++)
    {
        write(list_of_clinet[i] , map , strlen(map) );
        write(list_of_clinet[i] , "\n" , 1);
    }
}
 
void * handle_client (void * client){
    client_t clients = *(client_t *)client;
    int l_sock_client = clients.sock;
    int number_c = clients.client_number;
    free(client);

    for (int i =0 ; i<6 ; i++)
    {
    send_to_all(map[i]);
    }
    send_to_all("\n");

        while ( 1  )
        { // communication

             if (number_c ==1)
            {
                sem_wait(player1);
            
            }
            else{
                sem_wait(player2);
               
            }

     pollfd l_read_poll[ 2 ];

        l_read_poll[ 0 ].fd = STDIN_FILENO;
        l_read_poll[ 0 ].events = POLLIN;
        l_read_poll[ 1 ].fd = l_sock_client;
        l_read_poll[ 1 ].events = POLLIN;

            char l_buf[ 256 ];

            write(l_sock_client , "Your turn\n" , 10);
                   
            // select from fds
            int l_poll = poll( l_read_poll, 2, -1 );
            
            // data from client?
            if ( l_read_poll[ 1 ].revents & POLLIN )
            {
              
                int l_len = read( l_sock_client, l_buf, sizeof( l_buf ) );
                if ( l_len == 0 )
                {
                    log_msg( LOG_DEBUG, "Client closed socket!" );
                    close( l_sock_client );
                    break;
                }
                else if ( l_len < 0 )
                {
                    log_msg( LOG_ERROR, "Unable to read data from client." );
                    close( l_sock_client );
                    break;
                }
                else
                    log_msg( LOG_DEBUG, "Read %d bytes from client.", l_len );
                l_buf[l_len]='\0';
                int line =0;
                int colum = 0;
                sscanf(l_buf , "%i:%i" , &line , &colum);
                if (map[line-1][colum-1] == '.')
                  {
    if (number_c ==1)
    {
        map[line-1][colum-1] = 'O';
    }
    else{
        map[line-1][colum-1] = 'X';
    }
    
    // Send updated map to all
    for (int i =0 ; i<6 ; i++)
    {
        send_to_all(map[i]);
    }
    send_to_all("\n");

    if (number_c ==1)
    {
        sem_post(player2);  
    }
    else{
        sem_post(player1);  
    }
}
else
{

    char error_msg[] = "Invalid move! Cell already occupied.\n";
    write(l_sock_client, error_msg, strlen(error_msg));
    if (number_c ==1)
    {
        sem_post(player1);
    }
    else{
        sem_post(player2);
    }
}
         

     
                
                
                if ( l_len < 0 )
                {
                    log_msg( LOG_ERROR, "Unable to write data to stdout." );
                    exit( 1 );
                }

                // close request?
                if ( !strncasecmp( l_buf, "close", strlen( STR_CLOSE ) ) )
                {
                    log_msg( LOG_INFO, "Client sent 'close' request to close connection." );
                    close( l_sock_client );
                    log_msg( LOG_INFO, "Connection closed. Waiting for new client." );
                    break;
                }
            }
            // request for quit
            if ( !strncasecmp( l_buf, "quit", strlen( STR_QUIT ) ) )
            {
              
                close( l_sock_client );
                log_msg( LOG_INFO, "Request to 'quit' entered" );
                exit( 0 );
                }
        } // while communication
}

//***************************************************************************

int main( int t_narg, char **t_args )
{
    if ( t_narg <= 1 ) help( t_narg, t_args );

    int l_port = 0;

    // parsing arguments
    for ( int i = 1; i < t_narg; i++ )
    {
        if ( !strcmp( t_args[ i ], "-d" ) )
            g_debug = LOG_DEBUG;

        if ( !strcmp( t_args[ i ], "-h" ) )
            help( t_narg, t_args );

        if ( *t_args[ i ] != '-' && !l_port )
        {
            l_port = atoi( t_args[ i ] );
            break;
        }
    }

    if ( l_port <= 0 )
    {
        log_msg( LOG_INFO, "Bad or missing port number %d!", l_port );
        help( t_narg, t_args );
    }

    log_msg( LOG_INFO, "Server will listen on port: %d.", l_port );

    // socket creation
    int l_sock_listen = socket( AF_INET, SOCK_STREAM, 0 );
    if ( l_sock_listen == -1 )
    {
        log_msg( LOG_ERROR, "Unable to create socket.");
        exit( 1 );
    }

    in_addr l_addr_any = { INADDR_ANY };
    sockaddr_in l_srv_addr;
    l_srv_addr.sin_family = AF_INET;
    l_srv_addr.sin_port = htons( l_port );
    l_srv_addr.sin_addr = l_addr_any;

    // Enable the port number reusing
    int l_opt = 1;
    if ( setsockopt( l_sock_listen, SOL_SOCKET, SO_REUSEADDR, &l_opt, sizeof( l_opt ) ) < 0 )
      log_msg( LOG_ERROR, "Unable to set socket option!" );

    // assign port number to socket
    if ( bind( l_sock_listen, (const sockaddr * ) &l_srv_addr, sizeof( l_srv_addr ) ) < 0 )
    {
        log_msg( LOG_ERROR, "Bind failed!" );
        close( l_sock_listen );
        exit( 1 );
    }

    // listenig on set port
    if ( listen( l_sock_listen, 1 ) < 0 )
    {
        log_msg( LOG_ERROR, "Unable to listen on given port!" );
        close( l_sock_listen );
        exit( 1 );
    }

    log_msg( LOG_INFO, "Enter 'quit' to quit server." );




  sem_unlink("/player1_sem");
sem_unlink("/player2_sem");
player1 = sem_open("/player1_sem", O_CREAT, 0644, 1);
player2 = sem_open("/player2_sem", O_CREAT, 0644, 0);

    for (int i =0 ; i<6 ; i++)
     {
        for (int j =0 ; j<6 ; j++)
         {
                map[i][j]='.';
            
         }
        map[i][5] = '\0';
     } 



    // go!
    while ( 1 )
    {
        int l_sock_client = -1;

        // list of fd sources
        pollfd l_read_poll[ 2 ];

        l_read_poll[ 0 ].fd = STDIN_FILENO;
        l_read_poll[ 0 ].events = POLLIN;
        l_read_poll[ 1 ].fd = l_sock_listen;
        l_read_poll[ 1 ].events = POLLIN;

        while ( 1 ) // wait for new client
        {
            // select from fds
            int l_poll = poll( l_read_poll, 2, -1 );

            if ( l_poll < 0 )
            {
                log_msg( LOG_ERROR, "Function poll failed!" );
                exit( 1 );
            }

            if ( l_read_poll[ 0 ].revents & POLLIN )
            { // data on stdin
                char buf[ 128 ];
                
                int l_len = read( STDIN_FILENO, buf, sizeof( buf) );
                if ( l_len == 0 )
                {
                    log_msg( LOG_DEBUG, "Stdin closed." );
                    exit( 0 );
                }
                if ( l_len < 0 )
                {
                    log_msg( LOG_DEBUG, "Unable to read from stdin!" );
                    exit( 1 );
                }

                log_msg( LOG_DEBUG, "Read %d bytes from stdin", l_len );
                // request to quit?
                if ( !strncmp( buf, STR_QUIT, strlen( STR_QUIT ) ) )
                {
                    log_msg( LOG_INFO, "Request to 'quit' entered.");
                    close( l_sock_listen );
                    exit( 0 );
                }
            }

            if ( l_read_poll[ 1 ].revents & POLLIN )
            { // new client?
                sockaddr_in l_rsa;
                int l_rsa_size = sizeof( l_rsa );
                // new connection
                l_sock_client = accept( l_sock_listen, ( sockaddr * ) &l_rsa, ( socklen_t * ) &l_rsa_size );
                if ( l_sock_client == -1 )
                {
                    log_msg( LOG_ERROR, "Unable to accept new client." );
                    close( l_sock_listen );
                    exit( 1 );
                }
                uint l_lsa = sizeof( l_srv_addr );
                // my IP
                getsockname( l_sock_client, ( sockaddr * ) &l_srv_addr, &l_lsa );
                log_msg( LOG_INFO, "My IP: '%s'  port: %d",
                                 inet_ntoa( l_srv_addr.sin_addr ), ntohs( l_srv_addr.sin_port ) );
                // client IP
                getpeername( l_sock_client, ( sockaddr * ) &l_srv_addr, &l_lsa );
                log_msg( LOG_INFO, "Client IP: '%s'  port: %d",
                                 inet_ntoa( l_srv_addr.sin_addr ), ntohs( l_srv_addr.sin_port ) );


                
                concted_clients ++;
                list_of_clinet[concted_clients]=l_sock_client;


                
                
                if (concted_clients <3)
                {

                    pthread_t thread;
                    client_t  * client = (client_t*)malloc(sizeof(client_t));
                    client->sock = l_sock_client;
                    client->client_number = concted_clients;
                    pthread_create(&thread , NULL , handle_client , client);
                    pthread_detach(thread);
                }


                
            }

        } // while wait for client

        
    } // while ( 1 )

    return 0;
}
