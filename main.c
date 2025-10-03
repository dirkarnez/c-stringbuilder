#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct string_builder {
    char *buffer;
    unsigned int size;
    unsigned int capacity;
};

struct string_builder* string_builder_new(unsigned int initial_capacity) {
    initial_capacity = initial_capacity > 1 ? initial_capacity : 1;
    struct string_builder *sb = (struct string_builder *)malloc(sizeof(struct string_builder));
    if (!sb) return NULL; // Error handling
    sb->buffer = (char *)malloc(initial_capacity);
    if (!sb->buffer) { // Error handling
        free(sb);
        return NULL;
    }
    sb->size = 0;
    sb->capacity = initial_capacity;
    sb->buffer[0] = '\0'; // Initialize with null-terminated string
    return sb;
}

unsigned int string_builder_append(struct string_builder *sb, const char* content) {
    unsigned int content_length = strlen(content);
    if (content_length + sb->size + 1 > sb->capacity) { // +1 for null terminator
        while (content_length + sb->size + 1 > sb->capacity) {
            sb->capacity *= 2; // Double the capacity
        }
        char *new_buffer = (char *)realloc(sb->buffer, sb->capacity);
        if (!new_buffer) return sb->size; // Error handling
        sb->buffer = new_buffer;
    }
    memcpy(sb->buffer + sb->size, content, content_length);
    sb->size += content_length;
    sb->buffer[sb->size] = '\0'; // Null-terminate the string
    return sb->size;
}

const char* string_builder_get_string(struct string_builder *sb) {
    return sb->buffer;
}

void string_builder_close(struct string_builder *sb) {
    free(sb->buffer);
    free(sb);
}

int main() {
    struct string_builder *sb = string_builder_new(0);
    if (!sb) {
        fprintf(stderr, "Failed to create string builder\n");
        return 1;
    }

    string_builder_append(sb, "Hello");
    string_builder_append(sb, "-");
    string_builder_append(sb, "World!!");

    printf("%s\n", string_builder_get_string(sb));
    string_builder_close(sb);
    return 0;
}
