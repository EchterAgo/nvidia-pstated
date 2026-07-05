#pragma once

#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

/***** ***** ***** ***** ***** MACROS ***** ***** ***** ***** *****/

// Macro to check if a condition is true and jump to a label if it is not
#define ASSERT_TRUE(call, label) do {   \
  /* Evaluate the condition */          \
  int result = (call);                  \
                                        \
  /* Check if the condition is false */ \
  if (!result) {                        \
    /* Jump to the specified label */   \
    goto label;                         \
  }                                     \
} while (0);

// Macro to check if a condition is false and jump to a label if it is not
#define ASSERT_FALSE(call, label) do { \
  /* Evaluate the condition */         \
  int result = (call);                 \
                                       \
  /* Check if the condition is true */ \
  if (result) {                        \
    /* Jump to the specified label */  \
    goto label;                        \
  }                                    \
} while (0);

// Macro to check if there is a next argument
#define HAS_NEXT_ARG (i + 1 < argc)

// Macro to check if the current argument matches the given string
#define IS_OPTION(arg) (strcmp(argv[i], (arg)) == 0)

// Macro to safely free a pointer and set it to NULL
#define SAFE_FREE(ptr) do {     \
  /* Free the memory */         \
  free(ptr);                    \
                                \
  /* Set the pointer to NULL */ \
  ptr = NULL;                   \
} while (0);

// Macro to safely allocate memory and handle allocation failure
#define SAFE_MALLOC(ptr, size, label) do {                                     \
  /* Allocate the memory */                                                    \
  ptr = malloc(size);                                                          \
                                                                               \
  /* Check if the allocation was unsuccessful */                               \
  if (ptr == NULL) {                                                           \
    /* Print the error message to standard error */                            \
    fprintf(stderr, "%s:%d: Memory allocation failure\n", __FILE__, __LINE__); \
                                                                               \
    /* Jump to the specified label */                                          \
    goto label;                                                                \
  }                                                                            \
} while (0);

/***** ***** ***** ***** ***** STRUCTURES ***** ***** ***** ***** *****/

// Structure representing a PCI device address (domain:bus:device.function)
typedef struct {
  // Whether the domain was explicitly specified
  bool hasDomain;

  // PCI domain
  unsigned int domain;

  // PCI bus
  unsigned int bus;

  // PCI device
  unsigned int device;

  // PCI function
  unsigned int function;
} PciAddress;

/***** ***** ***** ***** ***** FUNCTIONS ***** ***** ***** ***** *****/

bool parse_pci_address(const char *arg, PciAddress *address);
bool parse_pci_address_array(const char *arg, const char *delimiter, const size_t max_count, PciAddress *addresses, size_t *count);
bool parse_ulong(const char *arg, unsigned long *value);
bool parse_ulong_array(const char *arg, const char *delimiter, const size_t max_count, unsigned long *values, size_t *count);
bool pci_address_matches(const PciAddress *device, const PciAddress *query);
