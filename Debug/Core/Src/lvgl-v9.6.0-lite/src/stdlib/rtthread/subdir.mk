################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/Src/lvgl-v9.6.0-lite/src/stdlib/rtthread/lv_mem_core_rtthread.c \
../Core/Src/lvgl-v9.6.0-lite/src/stdlib/rtthread/lv_sprintf_rtthread.c \
../Core/Src/lvgl-v9.6.0-lite/src/stdlib/rtthread/lv_string_rtthread.c 

OBJS += \
./Core/Src/lvgl-v9.6.0-lite/src/stdlib/rtthread/lv_mem_core_rtthread.o \
./Core/Src/lvgl-v9.6.0-lite/src/stdlib/rtthread/lv_sprintf_rtthread.o \
./Core/Src/lvgl-v9.6.0-lite/src/stdlib/rtthread/lv_string_rtthread.o 

C_DEPS += \
./Core/Src/lvgl-v9.6.0-lite/src/stdlib/rtthread/lv_mem_core_rtthread.d \
./Core/Src/lvgl-v9.6.0-lite/src/stdlib/rtthread/lv_sprintf_rtthread.d \
./Core/Src/lvgl-v9.6.0-lite/src/stdlib/rtthread/lv_string_rtthread.d 


# Each subdirectory must supply rules for building sources it contributes
Core/Src/lvgl-v9.6.0-lite/src/stdlib/rtthread/%.o Core/Src/lvgl-v9.6.0-lite/src/stdlib/rtthread/%.su Core/Src/lvgl-v9.6.0-lite/src/stdlib/rtthread/%.cyclo: ../Core/Src/lvgl-v9.6.0-lite/src/stdlib/rtthread/%.c Core/Src/lvgl-v9.6.0-lite/src/stdlib/rtthread/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DUSE_PWR_LDO_SUPPLY -DUSE_HAL_DRIVER -DSTM32H7A3xx -DARM_MATH_CM7 -c -I../Core/Inc -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Core/Inc/FFT-implementation-in-C-reduced" -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Core/Inc/UI_headers" -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Core/Inc/Audio_header" -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Core/Src/lvgl-v9.6.0-lite" -I../Drivers/STM32H7xx_HAL_Driver/Inc -I../Drivers/STM32H7xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32H7xx/Include -I../Drivers/CMSIS/Include -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Drivers/CMSIS_DSP/Include" -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Drivers/CMSIS_DSP/PrivateInclude" -O2 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Core-2f-Src-2f-lvgl-2d-v9-2e-6-2e-0-2d-lite-2f-src-2f-stdlib-2f-rtthread

clean-Core-2f-Src-2f-lvgl-2d-v9-2e-6-2e-0-2d-lite-2f-src-2f-stdlib-2f-rtthread:
	-$(RM) ./Core/Src/lvgl-v9.6.0-lite/src/stdlib/rtthread/lv_mem_core_rtthread.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/stdlib/rtthread/lv_mem_core_rtthread.d ./Core/Src/lvgl-v9.6.0-lite/src/stdlib/rtthread/lv_mem_core_rtthread.o ./Core/Src/lvgl-v9.6.0-lite/src/stdlib/rtthread/lv_mem_core_rtthread.su ./Core/Src/lvgl-v9.6.0-lite/src/stdlib/rtthread/lv_sprintf_rtthread.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/stdlib/rtthread/lv_sprintf_rtthread.d ./Core/Src/lvgl-v9.6.0-lite/src/stdlib/rtthread/lv_sprintf_rtthread.o ./Core/Src/lvgl-v9.6.0-lite/src/stdlib/rtthread/lv_sprintf_rtthread.su ./Core/Src/lvgl-v9.6.0-lite/src/stdlib/rtthread/lv_string_rtthread.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/stdlib/rtthread/lv_string_rtthread.d ./Core/Src/lvgl-v9.6.0-lite/src/stdlib/rtthread/lv_string_rtthread.o ./Core/Src/lvgl-v9.6.0-lite/src/stdlib/rtthread/lv_string_rtthread.su

.PHONY: clean-Core-2f-Src-2f-lvgl-2d-v9-2e-6-2e-0-2d-lite-2f-src-2f-stdlib-2f-rtthread

