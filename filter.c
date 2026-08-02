/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   filter.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anasimi <anasimi@learner.42.tech>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/02 10:48:11 by anasimi           #+#    #+#             */
/*   Updated: 2026/08/02 10:48:15 by anasimi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <errno.h>
#include <fcntl.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>




char * put_in_big(char *big_buffer , char *buff , ssize_t size){
    size_t old_size = strlen(big_buffer);
    size_t new_size = old_size + (size_t )size + 1;
    size_t i = 0;
    char *new = realloc(big_buffer , new_size );
    if (!new){
        perror("Error");
        free(big_buffer);
        return NULL;
    }
    while (i < (size_t)size){
        new[old_size + i] = buff[i];
        i++;
    }
    new[old_size + i]  = '\0';
    return new; 
}


void filter(char *text , char *mask){
    int i = 0;
    int j = 0;
    int start = 0;
    int len = strlen(mask);
    char star = '*';


    while (text[i]){
        j = 0;
        start = i;
        while ( text[i] && j < len && text[i] == mask[j]){
            i++;
            j++;
        }
        if (j == len){
            j = 0;
            while (j < len){
                write(1, &star , 1);
                j++;
            }
        }else{
            i = start;
            write(1, &text[i] , 1);
            i++;
        }
    }

}


int main(int argc, char **argv){


    if (argc != 2 || argv[1][0] == '\0'){
        return 1;
    }

    ssize_t line ; 
    char buff[256];
    char *big_buffer = malloc(1);
    char *tmp;
    if (!big_buffer){
        perror("Error");
        return 1;
    }
    big_buffer[0] = '\0';
    while ( (line = read(0 , buff , 256)) > 0){
        
        tmp = put_in_big(big_buffer , buff , line);
        if ( !tmp){
            perror("Error");
            free(big_buffer);
            return 1;
        }
        big_buffer = tmp;
    }
    filter(big_buffer , argv[1]);

    if (line < 0){
        perror("Error");
        free(big_buffer);
        return 1;
    }

    free(big_buffer);
    return 0;
}


