/*
 * CRC_ERR.c
 *
 *  Created on: 11 Sept 2025
 *      Author: feryt
 */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
#include <conio.h>

#define msg_size 64
#define crc_size 8

void array_printer(int arr[], int size) {
	for (int i = 0; i < size; i++) {
		printf("%d", arr[i]);
		fflush(stdout);
		if ((i + 1) % 8 == 0) printf(" ");
		fflush(stdout);
	}
	printf("\n");
	fflush(stdout);

}

void send(int message[], int divisor[], int transmitted_msg[], int crc_result[]) {

	//int crc[crc_size];
	int temp[msg_size + crc_size];

	for (int i = 0; i < msg_size; i++) {
		temp[i] = message[i];
	}
	for (int i = 0; i < crc_size; i++) {
		temp[msg_size + i] = 0;
	}

	printf("The message to be encoded (with zeros appended) is");
	fflush(stdout);
	array_printer(temp, msg_size+crc_size);


	for (int i = 0; i < msg_size; i++) {
		if (temp[i] == 1) {
			for (int j = 0; j <= crc_size; j++) {
				temp[i + j] = temp[i + j] ^ divisor[j];
			}
		}
	}

	for (int i = 0; i < crc_size; i++) {
		crc_result[i] = temp[msg_size + i];
	}


	for (int i = 0; i < msg_size; i++) {
	        transmitted_msg[i] = message[i];
	    }
	    for (int i = 0; i < crc_size; i++) {
	        transmitted_msg[msg_size + i] = crc_result[i];
	    }

	    printf("The final CRC is: ");
	    fflush(stdout);
	    array_printer(crc_result, crc_size);



}

int receive(int received_msg[], int divisor[]){

	int temp[msg_size+crc_size];

	for (int i=0; i< msg_size+crc_size; i++){
		temp[i] = received_msg[i];
	}

	printf("Received message with CRC: ");
	fflush(stdout);
	    array_printer(temp, msg_size + crc_size);


	for (int i = 0; i < msg_size; i++) {
			if (temp[i] == 1) {
				for (int j = 0; j <= crc_size; j++) {
					temp[i + j] = temp[i + j] ^ divisor[j];
				}
			}
		}

	int flag;
	 for (int i = msg_size; i < msg_size + crc_size; i++) {
	        if (temp[i] != 0) {
	            return 0;
	        }
	    }
	    return 1;
}

int main() {

	int msg[msg_size];
	int div[] = {1, 0, 0, 0, 0, 0, 1, 1, 1};
	int transmitted_msg[msg_size + crc_size];
	int crc[crc_size];


	char input[65];

	    printf("Enter your 64-bit message:");
	    fflush(stdout);
	    scanf("%64s", input);

	    for (int i = 0; i < msg_size; i++) {
	        if (input[i] == '1') {
	            msg[i] = 1;
	        } else {
	            msg[i] = 0;
	        }
	    }


	    printf("Original message: ");
	    fflush(stdout);
	    array_printer(msg, msg_size);

	        printf("Divisor: ");
	        fflush(stdout);
	        array_printer(div, 9);

	send(msg, div, transmitted_msg, crc);

	   printf("Full transmitted message (message + CRC): ");
	   fflush(stdout);
	    array_printer(transmitted_msg, msg_size + crc_size);

	    int received_msg[msg_size + crc_size];
	       for (int i = 0; i < msg_size + crc_size; i++) {
	           received_msg[i] = transmitted_msg[i];
	       }

	       char choice;
	           int index;
	           printf("Do you want to flip a bit to simulate error? (y/n): ");
	           fflush(stdout);
	           scanf(" %c", &choice);
	           if (choice == 'y' || choice == 'Y') {
	               printf("Enter bit index to flip (0 to %d): ", msg_size + crc_size - 1);
	               fflush(stdout);
	               scanf("%d", &index);
	               if (index >= 0 && index < msg_size + crc_size) {
	                   received_msg[index] ^= 1; // flip bit
	                   printf("Message after flipping bit %d:\n", index);
	                   fflush(stdout);
	                   array_printer(received_msg, msg_size + crc_size);
	               }
	           }

	int is_valid = receive(received_msg, div);

	    if (is_valid) {
	        printf("SUCCESS: No errors detected\n");
	        fflush(stdout);
	        printf("Mabrok, Alice said yes\n");
	        fflush(stdout);
	    } else {
	        printf("ERROR: Message corrupted\n");
	        fflush(stdout);
	        printf("Egypt says no to romance\n");
	        fflush(stdout);
	    }

}
