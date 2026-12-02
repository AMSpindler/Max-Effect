################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/Src/lvgl-v9.6.0-lite/src/stdlib/builtin/lv_mem_core_builtin.c \
../Core/Src/lvgl-v9.6.0-lite/src/stdlib/builtin/lv_sprintf_builtin.c \
../Core/Src/lvgl-v9.6.0-lite/src/stdlib/builtin/lv_string_builtin.c \
../Core/Src/lvgl-v9.6.0-lite/src/stdlib/builtin/lv_tlsf.c 

OBJS += \
./Core/Src/lvgl-v9.6.0-lite/src/stdlib/builtin/lv_mem_core_builtin.o \
./Core/Src/lvgl-v9.6.0-lite/src/stdlib/builtin/lv_sprintf_builtin.o \
./Core/Src/lvgl-v9.6.0-lite/src/stdlib/builtin/lv_string_builtin.o \
./Core/Src/lvgl-v9.6.0-lite/src/stdlib/builtin/lv_tlsf.o 

C_DEPS += \
./Core/Src/lvgl-v9.6.0-lite/src/stdlib/builtin/lv_mem_core_builtin.d \
./Core/Src/lvgl-v9.6.0-lite/src/stdlib/builtin/lv_sprintf_builtin.d \
./Core/Src/lvgl-v9.6.0-lite/src/stdlib/builtin/lv_string_builtin.d \
./Core/Src/lvgl-v9.6.0-lite/src/stdlib/builtin/lv_tlsf.d 


# Each subdirectory must supply rules for building sources it contributes
Core/Src/lvgl-v9.6.0-lite/src/stdlib/builtin/%.o Core/Src/lvgl-v9.6.0-lite/src/stdlib/builtin/%.su Core/Src/lvgl-v9.6.0-lite/src/stdlib/builtin/%.cyclo: ../Core/Src/lvgl-v9.6.0-lite/src/stdlib/builtin/%.c Core/Src/lvgl-v9.6.0-lite/src/stdlib/builtin/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DUSE_PWR_LDO_SUPPLY -DUSE_HAL_DRIVER -DSTM32H7A3xx -DARM_MATH_CM7 -c -I../Core/Inc -I"/Users/ewan/STM32CubeIDE/workspace_1.19.0/Max_Effect_H7_1.1/Core/Inc/FFT-implementation-in-C-reduced" -I"/Users/ewan/STM32CubeIDE/workspace_1.19.0/Max_Effect_H7_1.1/Core/Inc/UI_headers" -I"/Users/ewan/STM32CubeIDE/workspace_1.19.0/Max_Effect_H7_1.1/Core/Inc/Audio_header" -I"/Users/ewan/STM32CubeIDE/workspace_1.19.0/Max_Effect_H7_1.1/Core/Src/lvgl-v9.6.0-lite" -I../Drivers/STM32H7xx_HAL_Driver/Inc -I../Drivers/STM32H7xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32H7xx/Include -I../Drivers/CMSIS/Include -I"/Users/ewan/STM32CubeIDE/workspace_1.19.0/Max_Effect_H7_1.1/Drivers/CMSIS_DSP/Include" -I"/Users/ewan/STM32CubeIDE/workspace_1.19.0/Max_Effect_H7_1.1/Drivers/CMSIS_DSP/PrivateInclude" -O2 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Core-2f-Src-2f-lvgl-2d-v9-2e-6-2e-0-2d-lite-2f-src-2f-stdlib-2f-builtin

clean-Core-2f-Src-2f-lvgl-2d-v9-2e-6-2e-0-2d-lite-2f-src-2f-stdlib-2f-builtin:
	-$(RM) ./Core/Src/lvgl-v9.6.0-lite/src/stdlib/builtin/lv_mem_core_builtin.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/stdlib/builtin/lv_mem_core_builtin.d ./Core/Src/lvgl-v9.6.0-lite/src/stdlib/builtin/lv_mem_core_builtin.o ./Core/Src/lvgl-v9.6.0-lite/src/stdlib/builtin/lv_mem_core_builtin.su ./Core/Src/lvgl-v9.6.0-lite/src/stdlib/builtin/lv_sprintf_builtin.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/stdlib/builtin/lv_sprintf_builtin.d ./Core/Src/lvgl-v9.6.0-lite/src/stdlib/builtin/lv_sprintf_builtin.o ./Core/Src/lvgl-v9.6.0-lite/src/stdlib/builtin/lv_sprintf_builtin.su ./Core/Src/lvgl-v9.6.0-lite/src/stdlib/builtin/lv_string_builtin.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/stdlib/builtin/lv_string_builtin.d ./Core/Src/lvgl-v9.6.0-lite/src/stdlib/builtin/lv_string_builtin.o ./Core/Src/lvgl-v9.6.0-lite/src/stdlib/builtin/lv_string_builtin.su ./Core/Src/lvgl-v9.6.0-lite/src/stdlib/builtin/lv_tlsf.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/stdlib/builtin/lv_tlsf.d ./Core/Src/lvgl-v9.6.0-lite/src/stdlib/builtin/lv_tlsf.o ./Core/Src/lvgl-v9.6.0-lite/src/stdlib/builtin/lv_tlsf.su

.PHONY: clean-Core-2f-Src-2f-lvgl-2d-v9-2e-6-2e-0-2d-lite-2f-src-2f-stdlib-2f-builtin

