#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#define TLB_SIZE 16
#define PAGE_TABLE_SIZE 256
#define PAGE_SIZE 256
#define FRAME_SIZE 256
#define PHYSICAL_MEMORY_SIZE 65536

typedef struct {
    int page_number;
    int frame_number;
    int valid;
} TLBEntry;

TLBEntry tlb[TLB_SIZE];
int tlb_head = 0;

int page_table[PAGE_TABLE_SIZE];
int8_t physical_memory[PHYSICAL_MEMORY_SIZE];
int next_free_frame = 0;

int tlb_hits = 0;
int page_faults = 0;
int total_addresses = 0;

void init_system() {
    for (int i = 0; i < TLB_SIZE; i++) {
        tlb[i].valid = 0;
    }
    for (int i = 0; i < PAGE_TABLE_SIZE; i++) {
        page_table[i] = -1;
    }
}

void tlb_insert(int page_number, int frame_number) {
    tlb[tlb_head].page_number = page_number;
    tlb[tlb_head].frame_number = frame_number;
    tlb[tlb_head].valid = 1;
    tlb_head = (tlb_head + 1) % TLB_SIZE;
}

int tlb_lookup(int page_number) {
    for (int i = 0; i < TLB_SIZE; i++) {
        if (tlb[i].valid && tlb[i].page_number == page_number) {
            return tlb[i].frame_number;
        }
    }
    return -1;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Использование: %s <addresses.txt>\n", argv[0]);
        return 1;
    }

    FILE *address_file = fopen(argv[1], "r");
    if (!address_file) {
        perror("Ошибка при открытии файла с адресами");
        return 1;
    }

    FILE *backing_store = fopen("BACKING_STORE.bin", "rb");
    if (!backing_store) {
        perror("Ошибка при открытии BACKING_STORE.bin");
        fclose(address_file);
        return 1;
    }

    init_system();

    uint32_t logical_address;
    while (fscanf(address_file, "%u", &logical_address) == 1) {
        total_addresses++;
        
        uint16_t addr = logical_address & 0xFFFF;
        uint8_t page_number = (addr >> 8) & 0xFF;
        uint8_t offset = addr & 0xFF;

        int frame_number = tlb_lookup(page_number);
        
        if (frame_number != -1) {
            tlb_hits++;
        } else {
            frame_number = page_table[page_number];
            
            if (frame_number == -1) {
                page_faults++;
                frame_number = next_free_frame;
                next_free_frame++;
                
                if (frame_number >= 256) {
                    fprintf(stderr, "Закончилась физическая память!\n");
                    break;
                }
                
                fseek(backing_store, page_number * PAGE_SIZE, SEEK_SET);
                fread(&physical_memory[frame_number * FRAME_SIZE], 1, PAGE_SIZE, backing_store);
                
                page_table[page_number] = frame_number;
            }
            tlb_insert(page_number, frame_number);
        }

        int physical_address = (frame_number << 8) | offset;
        int8_t value = physical_memory[physical_address];

        printf("Virtual address: %u Physical address: %d Value: %d\n", logical_address, physical_address, value);
    }

    printf("Page Faults: %d\n", page_faults);
    printf("Page Fault Rate: %.3f\n", (float)page_faults / total_addresses);
    printf("TLB Hits: %d\n", tlb_hits);
    printf("TLB Hit Rate: %.3f\n", (float)tlb_hits / total_addresses);

    fclose(address_file);
    fclose(backing_store);
    return 0;
}
