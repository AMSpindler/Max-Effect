################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/Src/lvgl-v9.6.0-lite/src/draw/espressif/ppa/lv_draw_ppa.c \
../Core/Src/lvgl-v9.6.0-lite/src/draw/espressif/ppa/lv_draw_ppa_buf.c \
../Core/Src/lvgl-v9.6.0-lite/src/draw/espressif/ppa/lv_draw_ppa_fill.c \
../Core/Src/lvgl-v9.6.0-lite/src/draw/espressif/ppa/lv_draw_ppa_img.c 

OBJS += \
./Core/Src/lvgl-v9.6.0-lite/src/draw/espressif/ppa/lv_draw_ppa.o \
./Core/Src/lvgl-v9.6.0-lite/src/draw/espressif/ppa/lv_draw_ppa_buf.o \
./Core/Src/lvgl-v9.6.0-lite/src/draw/espressif/ppa/lv_draw_ppa_fill.o \
./Core/Src/lvgl-v9.6.0-lite/src/draw/espressif/ppa/lv_draw_ppa_img.o 

C_DEPS += \
./Core/Src/lvgl-v9.6.0-lite/src/draw/espressif/ppa/lv_draw_ppa.d \
./Core/Src/lvgl-v9.6.0-lite/src/draw/espressif/ppa/lv_draw_ppa_buf.d \
./Core/Src/lvgl-v9.6.0-lite/src/draw/espressif/ppa/lv_draw_ppa_fill.d \
./Core/Src/lvgl-v9.6.0-lite/src/draw/espressif/ppa/lv_draw_ppa_img.d 


# Each subdirectory must supply rules for building sources it contributes
Core/Src/lvgl-v9.6.0-lite/src/draw/espressif/ppa/%.o Core/Src/lvgl-v9.6.0-lite/src/draw/espressif/ppa/%.su Core/Src/lvgl-v9.6.0-lite/src/draw/espressif/ppa/%.cyclo: ../Core/Src/lvgl-v9.6.0-lite/src/draw/espressif/ppa/%.c Core/Src/lvgl-v9.6.0-lite/src/draw/espressif/ppa/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DUSE_PWR_LDO_SUPPLY -DUSE_HAL_DRIVER -DSTM32H7A3xx -DARM_MATH_CM7 -c -I../Core/Inc -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Core/Inc/FFT-implementation-in-C-reduced" -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Core/Inc/UI_headers" -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Core/Inc/Audio_header" -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Core/Src/lvgl-v9.6.0-lite" -I../Drivers/STM32H7xx_HAL_Driver/Inc -I../Drivers/STM32H7xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32H7xx/Include -I../Drivers/CMSIS/Include -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Drivers/CMSIS_DSP/Include" -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Drivers/CMSIS_DSP/PrivateInclude" -O2 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Core-2f-Src-2f-lvgl-2d-v9-2e-6-2e-0-2d-lite-2f-src-2f-draw-2f-espressif-2f-ppa

clean-Core-2f-Src-2f-lvgl-2d-v9-2e-6-2e-0-2d-lite-2f-src-2f-draw-2f-espressif-2f-ppa:
	-$(RM) ./Core/Src/lvgl-v9.6.0-lite/src/draw/espressif/ppa/lv_draw_ppa.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/draw/espressif/ppa/lv_draw_ppa.d ./Core/Src/lvgl-v9.6.0-lite/src/draw/espressif/ppa/lv_draw_ppa.o ./Core/Src/lvgl-v9.6.0-lite/src/draw/espressif/ppa/lv_draw_ppa.su ./Core/Src/lvgl-v9.6.0-lite/src/draw/espressif/ppa/lv_draw_ppa_buf.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/draw/espressif/ppa/lv_draw_ppa_buf.d ./Core/Src/lvgl-v9.6.0-lite/src/draw/espressif/ppa/lv_draw_ppa_buf.o ./Core/Src/lvgl-v9.6.0-lite/src/draw/espressif/ppa/lv_draw_ppa_buf.su ./Core/Src/lvgl-v9.6.0-lite/src/draw/espressif/ppa/lv_draw_ppa_fill.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/draw/espressif/ppa/lv_draw_ppa_fill.d ./Core/Src/lvgl-v9.6.0-lite/src/draw/espressif/ppa/lv_draw_ppa_fill.o ./Core/Src/lvgl-v9.6.0-lite/src/draw/espressif/ppa/lv_draw_ppa_fill.su ./Core/Src/lvgl-v9.6.0-lite/src/draw/espressif/ppa/lv_draw_ppa_img.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/draw/espressif/ppa/lv_draw_ppa_img.d ./Core/Src/lvgl-v9.6.0-lite/src/draw/espressif/ppa/lv_draw_ppa_img.o ./Core/Src/lvgl-v9.6.0-lite/src/draw/espressif/ppa/lv_draw_ppa_img.su

.PHONY: clean-Core-2f-Src-2f-lvgl-2d-v9-2e-6-2e-0-2d-lite-2f-src-2f-draw-2f-espressif-2f-ppa

