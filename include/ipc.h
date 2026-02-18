#ifndef IPC_H
#define IPC_H

#include "common.h"
#include <sys/ipc.h>
#include <sys/sem.h>
#include <sys/shm.h>
#include <sys/msg.h>

#define IPC_KEY_BASE  0x6000
#define SHM_KEY       (IPC_KEY_BASE + 1)
#define SEM_KEY       (IPC_KEY_BASE + 2)
#define MSG_PRIMI_KEY (IPC_KEY_BASE + 3)
#define MSG_SECONDI_KEY (IPC_KEY_BASE + 4)
#define MSG_COFFEE_KEY  (IPC_KEY_BASE + 5)
#define MSG_CASSA_KEY   (IPC_KEY_BASE + 6)
#define MSG_TICKET_KEY  (IPC_KEY_BASE + 7)
#define MSG_BLOCK_CASSA_KEY (IPC_KEY_BASE + 8)
#define MSG_ADD_USERS_KEY (IPC_KEY_BASE + 9)

#define SEM_SHM        0
#define SEM_READY      1
#define SEM_GO         2
#define SEM_STATION_PRIMI   3
#define SEM_STATION_SECONDI 4
#define SEM_STATION_COFFEE  5
#define SEM_STATION_CASSA   6
#define SEM_TAVOLI     7
#define SEM_REFILL     8
#define N_SEMAPHORES   9

/* Memoria condivisa */
typedef struct {
    SimState sim;
    int operator_station[MAX_WORKERS];  /* assegnazione giorno: ST_* per ogni operatore */
    Station stations[4];   /* [0]=primi, [1]=secondi, [2]=coffee, [3]=cassa */
    Tavoli tavoli;
    Statistics stats;
    int waiting_end_of_day;
    int n_tipi_primi;      /* da menu */
    int n_tipi_secondi;
    /* Versione completa */
    UserInfo users_info[MAX_USERS];     /* info utenti (ticket, gruppo) */
    int nof_users_info;                 /* numero utenti creati finora */
    CassaState cassa_state;             /* stato blocco cassa */
    int groups[MAX_USERS];              /* group_id per ogni user_id */
    int nof_groups;                     /* numero gruppi */
} ShmLayout;

/* Richiesta servizio (utente -> operatore) */
typedef struct {
    long mtype;
    int user_pid;
    int user_id;
    int station_type;     /* ST_PRIMI, ST_SECONDI, ST_COFFEE */
    int choice_index;     /* quale primo/secondo/caffè (0..n-1) */
    int request_minute;
} MsgRequestService;

/* Risposta (operatore -> utente) */
typedef struct {
    long mtype;
    int served;           /* 1 = servito, 0 = piatto finito scegli altro */
    int new_choice;       /* se served=0, indice alternativo suggerito */
} MsgReplyService;

/* Richiesta pagamento (utente -> cassiere) */
typedef struct {
    long mtype;
    int user_pid;
    int user_id;
    int user_type;              /* UT_WITHOUT_TICKET o UT_WITH_TICKET */
    int group_id;               /* -1=singolo, >=0=gruppo */
    int n_users_in_group;       /* numero utenti nel gruppo */
    int n_primi;
    int n_secondi;
    int n_caffe;
} MsgRequestPayment;

/* Richiesta blocco cassa (communication_disorder) */
typedef struct {
    long mtype;
    int duration;               /* secondi da bloccare */
} MsgRequestBlockCassa;

/* Richiesta lettura ticket */
typedef struct {
    long mtype;
    int user_pid;
    int user_id;
} MsgRequestTicket;

/* Risposta lettura ticket */
typedef struct {
    long mtype;
    int has_ticket;             /* 1 = ha ticket, 0 = non ha ticket */
} MsgReplyTicket;

/* Messaggi per aggiungere utenti */
typedef struct {
    long mtype;
    int nof_new_users;
} MsgRequestAddUsers;

/* Risposta pagamento */
typedef struct {
    long mtype;
    int ok;
    long totale;
} MsgReplyPayment;

#define MSG_TYPE_REQUEST  1
#define MSG_TYPE_REPLY    2

int ipc_create(const Config *cfg, key_t key_id);
void ipc_destroy(void);
int ipc_attach(const Config *cfg, key_t key_id);

extern int shm_id;
extern int sem_id;
extern int msg_primi_id, msg_secondi_id, msg_coffee_id, msg_cassa_id;
extern int msg_ticket_id, msg_block_cassa_id, msg_add_users_id;
extern ShmLayout *shm;

int ipc_sem_wait(int sem_num);
int ipc_sem_post(int sem_num);

#endif
