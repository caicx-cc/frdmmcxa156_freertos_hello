#ifndef LOG_H
#define LOG_H

#include "cmsis_compiler.h"
#include "FreeRTOS.h"
#include "SEGGER_RTT.h"
#include "task.h"
#include <inttypes.h>
#include <stdarg.h>
#include <stdint.h>


#ifndef MODULE_NAME
#define MODULE_NAME "unknown"
#endif



#ifndef LOG_BUFFER_INDEX
#define LOG_BUFFER_INDEX (0)
#endif

#define log_get_tick() ((uint32_t)xTaskGetTickCount())

#define LOG_LEVEL_NONE (0)
#define LOG_LEVEL_FATAL (1)
#define LOG_LEVEL_ERROR (2)
#define LOG_LEVEL_WARN (3)
#define LOG_LEVEL_INFO (4)
#define LOG_LEVEL_DEBUG (5)

#ifndef LOG_FILTER_LEVEL
#define LOG_FILTER_LEVEL LOG_LEVEL_DEBUG
#endif

__STATIC_INLINE void LOG_ASSERT(int condition, const char *file, int line, const char *func, const char *cond_str)
{
    if (!(condition))
    {
        SEGGER_RTT_printf(LOG_BUFFER_INDEX,
                          RTT_CTRL_TEXT_BRIGHT_RED "%010" PRIu32 " [A] "
                                                   "%s:%d: %s: assertion `%s` failed." RTT_CTRL_RESET "\n",
                          log_get_tick(), file, line, func, cond_str);
        taskDISABLE_INTERRUPTS();
        for (;;)
        {
        }
    }
}
#define LOG_ASSERT(condition) LOG_ASSERT(condition, __FILE__, __LINE__, __func__, #condition)

#if (LOG_FILTER_LEVEL >= LOG_LEVEL_FATAL)
__attribute__((noreturn)) __STATIC_INLINE void LOG_FATAL(const char *format, ...)
{
    va_list args;
    va_start(args, format);
    SEGGER_RTT_printf(LOG_BUFFER_INDEX, RTT_CTRL_TEXT_BRIGHT_RED "%010" PRIu32 " [F] ", log_get_tick());
    SEGGER_RTT_vprintf(LOG_BUFFER_INDEX, format, &args);
    SEGGER_RTT_printf(LOG_BUFFER_INDEX, RTT_CTRL_RESET "\n");
    va_end(args);
    taskDISABLE_INTERRUPTS();
    for (;;)
    {
    }
}
#else
__STATIC_INLINE void LOG_FATAL(const char *format, ...)
{
    (void)format;
}
#endif

#if (LOG_FILTER_LEVEL >= LOG_LEVEL_ERROR)
__STATIC_INLINE void LOG_ERROR(const char *format, ...)
{
    va_list args;
    va_start(args, format);
    SEGGER_RTT_printf(LOG_BUFFER_INDEX, RTT_CTRL_TEXT_BRIGHT_MAGENTA "%010" PRIu32 " [E] ", log_get_tick());
    SEGGER_RTT_vprintf(LOG_BUFFER_INDEX, format, &args);
    SEGGER_RTT_printf(LOG_BUFFER_INDEX, RTT_CTRL_RESET "\n");
    va_end(args);
}
#else
__STATIC_INLINE void LOG_ERROR(const char *format, ...)
{
    (void)format;
}
#endif

#if (LOG_FILTER_LEVEL >= LOG_LEVEL_WARN)
__STATIC_INLINE void LOG_WARN(const char *format, ...)
{
    va_list args;
    va_start(args, format);
    SEGGER_RTT_printf(LOG_BUFFER_INDEX, RTT_CTRL_TEXT_BRIGHT_YELLOW "%010" PRIu32 " [W] ", log_get_tick());
    SEGGER_RTT_vprintf(LOG_BUFFER_INDEX, format, &args);
    SEGGER_RTT_printf(LOG_BUFFER_INDEX, RTT_CTRL_RESET "\n");
    va_end(args);
}
#else
__STATIC_INLINE void LOG_WARN(const char *format, ...)
{
    (void)format;
}
#endif

#if (LOG_FILTER_LEVEL >= LOG_LEVEL_INFO)
__STATIC_INLINE void LOG_INFO(const char *format, ...)
{
    va_list args;
    va_start(args, format);
    SEGGER_RTT_printf(LOG_BUFFER_INDEX, RTT_CTRL_TEXT_BRIGHT_BLUE "%010" PRIu32 " [I] ", log_get_tick());
    SEGGER_RTT_vprintf(LOG_BUFFER_INDEX, format, &args);
    SEGGER_RTT_printf(LOG_BUFFER_INDEX, RTT_CTRL_RESET "\n");
    va_end(args);
}
#else
__STATIC_INLINE void LOG_INFO(const char *format, ...)
{
    (void)format;
}
#endif

#if (LOG_FILTER_LEVEL >= LOG_LEVEL_DEBUG)
__STATIC_INLINE void LOG_DEBUG(const char *format, ...)
{
    va_list args;
    va_start(args, format);
    SEGGER_RTT_printf(LOG_BUFFER_INDEX, "\x1B[37m" "%010" PRIu32 " [D] ", log_get_tick());
    SEGGER_RTT_vprintf(LOG_BUFFER_INDEX, format, &args);
    SEGGER_RTT_printf(LOG_BUFFER_INDEX, RTT_CTRL_RESET "\n");
    va_end(args);
}
#else
__STATIC_INLINE void LOG_DEBUG(const char *format, ...)
{
    (void)format;
}
#endif

#if 1
#define __ASSERT(condition)    \
    do                         \
    {                          \
        LOG_ASSERT(condition); \
    } while (0)

#define __FATAL(format, ...)                                    \
    do                                                          \
    {                                                           \
        LOG_FATAL("[" MODULE_NAME "] " format, ##__VA_ARGS__);  \
    } while (0)

#define __ERROR(format, ...)                                    \
    do                                                          \
    {                                                           \
        LOG_ERROR("[" MODULE_NAME "] " format, ##__VA_ARGS__);  \
    } while (0)

#define __WARN(format, ...)                                     \
    do                                                          \
    {                                                           \
        LOG_WARN("[" MODULE_NAME "] " format, ##__VA_ARGS__);   \
    } while (0)

#define __INFO(format, ...)                                     \
    do                                                          \
    {                                                           \
        LOG_INFO("[" MODULE_NAME "] " format, ##__VA_ARGS__);   \
    } while (0)

#define __DEBUG(format, ...)                                    \
    do                                                          \
    {                                                           \
        LOG_DEBUG("[" MODULE_NAME "] " format, ##__VA_ARGS__);  \
    } while (0)

/* Reference template: */
// #define MODULE_NAME "module"
#endif

#endif // LOG_H
