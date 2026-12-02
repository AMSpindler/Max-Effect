################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/Src/lvgl-v9.6.0-lite/env_support/pikascript/pika_lv_point_t.c \
../Core/Src/lvgl-v9.6.0-lite/env_support/pikascript/pika_lv_timer_t.c \
../Core/Src/lvgl-v9.6.0-lite/env_support/pikascript/pika_lv_wegit.c \
../Core/Src/lvgl-v9.6.0-lite/env_support/pikascript/pika_lvgl.c \
../Core/Src/lvgl-v9.6.0-lite/env_support/pikascript/pika_lvgl_indev_t.c \
../Core/Src/lvgl-v9.6.0-lite/env_support/pikascript/pika_lvgl_lv_event.c \
../Core/Src/lvgl-v9.6.0-lite/env_support/pikascript/pika_lvgl_lv_obj.c \
../Core/Src/lvgl-v9.6.0-lite/env_support/pikascript/pika_lvgl_lv_style_t.c 

OBJS += \
./Core/Src/lvgl-v9.6.0-lite/env_support/pikascript/pika_lv_point_t.o \
./Core/Src/lvgl-v9.6.0-lite/env_support/pikascript/pika_lv_timer_t.o \
./Core/Src/lvgl-v9.6.0-lite/env_support/pikascript/pika_lv_wegit.o \
./Core/Src/lvgl-v9.6.0-lite/env_support/pikascript/pika_lvgl.o \
./Core/Src/lvgl-v9.6.0-lite/env_support/pikascript/pika_lvgl_indev_t.o \
./Core/Src/lvgl-v9.6.0-lite/env_support/pikascript/pika_lvgl_lv_event.o \
./Core/Src/lvgl-v9.6.0-lite/env_support/pikascript/pika_lvgl_lv_obj.o \
./Core/Src/lvgl-v9.6.0-lite/env_support/pikascript/pika_lvgl_lv_style_t.o 

C_DEPS += \
./Core/Src/lvgl-v9.6.0-lite/env_support/pikascript/pika_lv_point_t.d \
./Core/Src/lvgl-v9.6.0-lite/env_support/pikascript/pika_lv_timer_t.d \
./Core/Src/lvgl-v9.6.0-lite/env_support/pikascript/pika_lv_wegit.d \
./Core/Src/lvgl-v9.6.0-lite/env_support/pikascript/pika_lvgl.d \
./Core/Src/lvgl-v9.6.0-lite/env_support/pikascript/pika_lvgl_indev_t.d \
./Core/Src/lvgl-v9.6.0-lite/env_support/pikascript/pika_lvgl_lv_event.d \
./Core/Src/lvgl-v9.6.0-lite/env_support/pikascript/pika_lvgl_lv_obj.d \
./Core/Src/lvgl-v9.6.0-lite/env_support/pikascript/pika_lvgl_lv_style_t.d 


# Each subdirectory must supply rules for building sources it contributes
Core/Src/lvgl-v9.6.0-lite/env_support/pikascript/%.o Core/Src/lvgl-v9.6.0-lite/env_support/pikascript/%.su Core/Src/lvgl-v9.6.0-lite/env_support/pikascript/%.cyclo: ../Core/Src/lvgl-v9.6.0-lite/env_support/pikascript/%.c Core/Src/lvgl-v9.6.0-lite/env_support/pikascript/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DUSE_PWR_LDO_SUPPLY -DUSE_HAL_DRIVER -DSTM32H7A3xx -DARM_MATH_CM7 -c -I../Core/Inc -I"/Users/ewan/STM32CubeIDE/workspace_1.19.0/Max_Effect_H7_1.1/Core/Inc/FFT-implementation-in-C-reduced" -I"/Users/ewan/STM32CubeIDE/workspace_1.19.0/Max_Effect_H7_1.1/Core/Inc/UI_headers" -I"/Users/ewan/STM32CubeIDE/workspace_1.19.0/Max_Effect_H7_1.1/Core/Inc/Audio_header" -I"/Users/ewan/STM32CubeIDE/workspace_1.19.0/Max_Effect_H7_1.1/Core/Src/lvgl-v9.6.0-lite" -I../Drivers/STM32H7xx_HAL_Driver/Inc -I../Drivers/STM32H7xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32H7xx/Include -I../Drivers/CMSIS/Include -I"/Users/ewan/STM32CubeIDE/workspace_1.19.0/Max_Effect_H7_1.1/Drivers/CMSIS_DSP/Include" -I"/Users/ewan/STM32CubeIDE/workspace_1.19.0/Max_Effect_H7_1.1/Drivers/CMSIS_DSP/PrivateInclude" -O2 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Core-2f-Src-2f-lvgl-2d-v9-2e-6-2e-0-2d-lite-2f-env_support-2f-pikascript

clean-Core-2f-Src-2f-lvgl-2d-v9-2e-6-2e-0-2d-lite-2f-env_support-2f-pikascript:
	-$(RM) ./Core/Src/lvgl-v9.6.0-lite/env_support/pikascript/pika_lv_point_t.cyclo ./Core/Src/lvgl-v9.6.0-lite/env_support/pikascript/pika_lv_point_t.d ./Core/Src/lvgl-v9.6.0-lite/env_support/pikascript/pika_lv_point_t.o ./Core/Src/lvgl-v9.6.0-lite/env_support/pikascript/pika_lv_point_t.su ./Core/Src/lvgl-v9.6.0-lite/env_support/pikascript/pika_lv_timer_t.cyclo ./Core/Src/lvgl-v9.6.0-lite/env_support/pikascript/pika_lv_timer_t.d ./Core/Src/lvgl-v9.6.0-lite/env_support/pikascript/pika_lv_timer_t.o ./Core/Src/lvgl-v9.6.0-lite/env_support/pikascript/pika_lv_timer_t.su ./Core/Src/lvgl-v9.6.0-lite/env_support/pikascript/pika_lv_wegit.cyclo ./Core/Src/lvgl-v9.6.0-lite/env_support/pikascript/pika_lv_wegit.d ./Core/Src/lvgl-v9.6.0-lite/env_support/pikascript/pika_lv_wegit.o ./Core/Src/lvgl-v9.6.0-lite/env_support/pikascript/pika_lv_wegit.su ./Core/Src/lvgl-v9.6.0-lite/env_support/pikascript/pika_lvgl.cyclo ./Core/Src/lvgl-v9.6.0-lite/env_support/pikascript/pika_lvgl.d ./Core/Src/lvgl-v9.6.0-lite/env_support/pikascript/pika_lvgl.o ./Core/Src/lvgl-v9.6.0-lite/env_support/pikascript/pika_lvgl.su ./Core/Src/lvgl-v9.6.0-lite/env_support/pikascript/pika_lvgl_indev_t.cyclo ./Core/Src/lvgl-v9.6.0-lite/env_support/pikascript/pika_lvgl_indev_t.d ./Core/Src/lvgl-v9.6.0-lite/env_support/pikascript/pika_lvgl_indev_t.o ./Core/Src/lvgl-v9.6.0-lite/env_support/pikascript/pika_lvgl_indev_t.su ./Core/Src/lvgl-v9.6.0-lite/env_support/pikascript/pika_lvgl_lv_event.cyclo ./Core/Src/lvgl-v9.6.0-lite/env_support/pikascript/pika_lvgl_lv_event.d ./Core/Src/lvgl-v9.6.0-lite/env_support/pikascript/pika_lvgl_lv_event.o ./Core/Src/lvgl-v9.6.0-lite/env_support/pikascript/pika_lvgl_lv_event.su ./Core/Src/lvgl-v9.6.0-lite/env_support/pikascript/pika_lvgl_lv_obj.cyclo ./Core/Src/lvgl-v9.6.0-lite/env_support/pikascript/pika_lvgl_lv_obj.d ./Core/Src/lvgl-v9.6.0-lite/env_support/pikascript/pika_lvgl_lv_obj.o ./Core/Src/lvgl-v9.6.0-lite/env_support/pikascript/pika_lvgl_lv_obj.su ./Core/Src/lvgl-v9.6.0-lite/env_support/pikascript/pika_lvgl_lv_style_t.cyclo ./Core/Src/lvgl-v9.6.0-lite/env_support/pikascript/pika_lvgl_lv_style_t.d ./Core/Src/lvgl-v9.6.0-lite/env_support/pikascript/pika_lvgl_lv_style_t.o ./Core/Src/lvgl-v9.6.0-lite/env_support/pikascript/pika_lvgl_lv_style_t.su

.PHONY: clean-Core-2f-Src-2f-lvgl-2d-v9-2e-6-2e-0-2d-lite-2f-env_support-2f-pikascript

