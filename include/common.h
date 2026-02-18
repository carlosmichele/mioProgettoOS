#ifndef COMMON_H
#define COMMON_H

#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <sys/types.h>
#include <limits.h>

#define MAX_DAYS           365
#define MAX_STATION_SEATS  32
#define MAX_TABLE_SEATS    128
#define MAX_WORKERS        32
#define MAX_USERS          256
#define MAX_PRIMI          8
#define MAX_SECONDI        8
#define MAX_COFFEE_TYPES   4
#define N_STATIONS         4   /* primi, secondi, coffee, cassa */
#define NAME_LEN           48

/* Tipi stazione */
enum station_type { ST_PRIMI = 0, ST_SECONDI = 1, ST_COFFEE = 2, ST_CASSA = 3 };

/* Configurazione da file */
typedef struct {
    int SIM_DURATION;
    int NOF_WORKERS;
    int NOF_USERS;
    int OVERLOAD_THRESHOLD;
    int NOF_PAUSE;              /* max pause per operatore per giornata */
    int NOF_WK_SEATS_PRIMI;
    int NOF_WK_SEATS_SECONDI;
    int NOF_WK_SEATS_COFFEE;
    int NOF_WK_SEATS_CASSA;
    int NOF_TABLE_SEATS;
    long N_NANO_SECS;           /* 1 minuto simulato = N_NANO_SECS ns */
    int OPEN_TIME;              /* minuto apertura (0) */
    int CLOSE_TIME;             /* minuto chiusura (es. 480) */
    /* Tempi servizio (secondi) */
    int AVG_SRVC_PRIMI;
    int AVG_SRVC_MAIN_COURSE;
    int AVG_SRVC_COFFEE;
    int AVG_SRVC_CASSA;
    /* Refill */
    int AVG_REFILL_PRIMI;
    int AVG_REFILL_SECONDI;
    int MAX_PORZIONI_PRIMI;
    int MAX_PORZIONI_SECONDI;
    /* Prezzi (centesimi o unità) */
    int PRICE_PRIMI;
    int PRICE_SECONDI;
    int PRICE_COFFEE;
    /* Versione completa */
    int STOP_DURATION;          /* durata blocco cassa (secondi) */
    int MAX_USERS_PER_GROUP;    /* max utenti per gruppo */
    int AVG_REFILL_TIME;        /* tempo medio refill (secondi) */
    int SCONTO_TICKET;          /* sconto per utenti con ticket (%) */
} Config;

/* Menu (primi, secondi, dolce/caffè) - letto da menu.txt */
typedef struct {
    char primi[MAX_PRIMI][NAME_LEN];
    int n_primi;
    char secondi[MAX_SECONDI][NAME_LEN];
    int n_secondi;
    int has_dolce_caffe; /* 1 = disponibile */
} Menu;

/* Postazione: una slot in una stazione, occupata da un operatore o libera */
typedef struct {
    int operator_pid;   /* -1 = libera */
} Postazione;

/* Stazione: tipo + postazioni + porzioni (per primi/secondi) */
typedef struct {
    enum station_type type;
    Postazione postazioni[MAX_STATION_SEATS];
    int n_seats;
    int porzioni[MAX_PRIMI];     /* per primi: porzioni per tipo; per secondi idem */
    int n_tipi;                  /* numero tipi piatto in questa stazione */
} Station;

/* Tavoli: posti a sedere */
typedef struct {
    int posti_occupati;          /* quanti posti occupati */
} Tavoli;

/* Stato simulazione in shm */
typedef struct {
    int current_day;
    int current_minute;
    int running;
    int end_reason;             /* 0=none, 1=timeout, 2=overload */
    int init_ready_count;
} SimState;

/* Statistiche (aggiornate da operatori/cassiere/utenti) */
typedef struct {
    int utenti_serviti;
    int utenti_non_serviti;
    int piatti_distribuiti_primi;
    int piatti_distribuiti_secondi;
    int piatti_distribuiti_coffee;
    int piatti_avanzati_primi;
    int piatti_avanzati_secondi;
    int piatti_avanzati_coffee;
    double tempo_attesa_primi;
    double tempo_attesa_secondi;
    double tempo_attesa_coffee;
    double tempo_attesa_cassa;
    int operatori_attivi;
    int pause_totali;
    long ricavo_totale;         /* centesimi */
    /* Per giorno */
    int daily_utenti_serviti[MAX_DAYS];
    int daily_utenti_non_serviti[MAX_DAYS];
    int daily_piatti_primi[MAX_DAYS];
    int daily_piatti_secondi[MAX_DAYS];
    int daily_piatti_coffee[MAX_DAYS];
    int daily_piatti_avanzati_primi[MAX_DAYS];
    int daily_piatti_avanzati_secondi[MAX_DAYS];
    int daily_piatti_avanzati_coffee[MAX_DAYS];
    double daily_attesa_primi[MAX_DAYS];
    double daily_attesa_secondi[MAX_DAYS];
    double daily_attesa_coffee[MAX_DAYS];
    double daily_attesa_cassa[MAX_DAYS];
    int daily_operatori_attivi[MAX_DAYS];
    int daily_pause[MAX_DAYS];
    long daily_ricavo[MAX_DAYS];
} Statistics;

/* Tipo utente: con ticket (80%) o senza (20%) */
enum user_type { UT_WITHOUT_TICKET = 0, UT_WITH_TICKET = 1 };

/* Informazioni utente (per assegnazione gruppo) */
typedef struct {
    int user_id;
    int user_type;              /* UT_WITHOUT_TICKET o UT_WITH_TICKET */
    int group_id;               /* gruppo di cui fa parte (-1=singolo) */
} UserInfo;

/* Stato cassa bloccato */
typedef struct {
    int blocked;                /* 1=bloccato, 0=funzionante */
    int block_end_minute;       /* minuto in cui finisce il blocco */
} CassaState;

#endif
