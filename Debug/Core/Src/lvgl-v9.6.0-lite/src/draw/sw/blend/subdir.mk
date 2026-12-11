################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/Src/lvgl-v9.6.0-lite/src/draw/sw/blend/lv_draw_sw_blend.c \
../Core/Src/lvgl-v9.6.0-lite/src/draw/sw/blend/lv_draw_sw_blend_to_a8.c \
../Core/Src/lvgl-v9.6.0-lite/src/draw/sw/blend/lv_draw_sw_blend_to_al88.c \
../Core/Src/lvgl-v9.6.0-lite/src/draw/sw/blend/lv_draw_sw_blend_to_argb8888.c \
../Core/Src/lvgl-v9.6.0-lite/src/draw/sw/blend/lv_draw_sw_blend_to_argb8888_premultiplied.c \
../Core/Src/lvgl-v9.6.0-lite/src/draw/sw/blend/lv_draw_sw_blend_to_i1.c \
../Core/Src/lvgl-v9.6.0-lite/src/draw/sw/blend/lv_draw_sw_blend_to_l8.c \
../Core/Src/lvgl-v9.6.0-lite/src/draw/sw/blend/lv_draw_sw_blend_to_rgb565.c \
../Core/Src/lvgl-v9.6.0-lite/src/draw/sw/blend/lv_draw_sw_blend_to_rgb565_swapped.c \
../Core/Src/lvgl-v9.6.0-lite/src/draw/sw/blend/lv_draw_sw_blend_to_rgb888.c 

OBJS += \
./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/blend/lv_draw_sw_blend.o \
./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/blend/lv_draw_sw_blend_to_a8.o \
./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/blend/lv_draw_sw_blend_to_al88.o \
./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/blend/lv_draw_sw_blend_to_argb8888.o \
./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/blend/lv_draw_sw_blend_to_argb8888_premultiplied.o \
./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/blend/lv_draw_sw_blend_to_i1.o \
./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/blend/lv_draw_sw_blend_to_l8.o \
./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/blend/lv_draw_sw_blend_to_rgb565.o \
./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/blend/lv_draw_sw_blend_to_rgb565_swapped.o \
./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/blend/lv_draw_sw_blend_to_rgb888.o 

C_DEPS += \
./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/blend/lv_draw_sw_blend.d \
./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/blend/lv_draw_sw_blend_to_a8.d \
./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/blend/lv_draw_sw_blend_to_al88.d \
./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/blend/lv_draw_sw_blend_to_argb8888.d \
./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/blend/lv_draw_sw_blend_to_argb8888_premultiplied.d \
./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/blend/lv_draw_sw_blend_to_i1.d \
./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/blend/lv_draw_sw_blend_to_l8.d \
./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/blend/lv_draw_sw_blend_to_rgb565.d \
./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/blend/lv_draw_sw_blend_to_rgb565_swapped.d \
./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/blend/lv_draw_sw_blend_to_rgb888.d 


# Each subdirectory must supply rules for building sources it contributes
Core/Src/lvgl-v9.6.0-lite/src/draw/sw/blend/%.o Core/Src/lvgl-v9.6.0-lite/src/draw/sw/blend/%.su Core/Src/lvgl-v9.6.0-lite/src/draw/sw/blend/%.cyclo: ../Core/Src/lvgl-v9.6.0-lite/src/draw/sw/blend/%.c Core/Src/lvgl-v9.6.0-lite/src/draw/sw/blend/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DUSE_PWR_LDO_SUPPLY -DUSE_HAL_DRIVER -DSTM32H7A3xx -DARM_MATH_CM7 -c -I../Core/Inc -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Core/Inc/FFT-implementation-in-C-reduced" -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Core/Inc/UI_headers" -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Core/Inc/Audio_header" -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Core/Src/lvgl-v9.6.0-lite" -I../Drivers/STM32H7xx_HAL_Driver/Inc -I../Drivers/STM32H7xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32H7xx/Include -I../Drivers/CMSIS/Include -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Drivers/CMSIS_DSP/Include" -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Drivers/CMSIS_DSP/PrivateInclude" -O2 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Core-2f-Src-2f-lvgl-2d-v9-2e-6-2e-0-2d-lite-2f-src-2f-draw-2f-sw-2f-blend

clean-Core-2f-Src-2f-lvgl-2d-v9-2e-6-2e-0-2d-lite-2f-src-2f-draw-2f-sw-2f-blend:
	-$(RM) ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/blend/lv_draw_sw_blend.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/blend/lv_draw_sw_blend.d ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/blend/lv_draw_sw_blend.o ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/blend/lv_draw_sw_blend.su ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/blend/lv_draw_sw_blend_to_a8.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/blend/lv_draw_sw_blend_to_a8.d ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/blend/lv_draw_sw_blend_to_a8.o ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/blend/lv_draw_sw_blend_to_a8.su ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/blend/lv_draw_sw_blend_to_al88.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/blend/lv_draw_sw_blend_to_al88.d ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/blend/lv_draw_sw_blend_to_al88.o ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/blend/lv_draw_sw_blend_to_al88.su ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/blend/lv_draw_sw_blend_to_argb8888.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/blend/lv_draw_sw_blend_to_argb8888.d ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/blend/lv_draw_sw_blend_to_argb8888.o ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/blend/lv_draw_sw_blend_to_argb8888.su ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/blend/lv_draw_sw_blend_to_argb8888_premultiplied.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/blend/lv_draw_sw_blend_to_argb8888_premultiplied.d ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/blend/lv_draw_sw_blend_to_argb8888_premultiplied.o ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/blend/lv_draw_sw_blend_to_argb8888_premultiplied.su ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/blend/lv_draw_sw_blend_to_i1.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/blend/lv_draw_sw_blend_to_i1.d ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/blend/lv_draw_sw_blend_to_i1.o ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/blend/lv_draw_sw_blend_to_i1.su ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/blend/lv_draw_sw_blend_to_l8.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/blend/lv_draw_sw_blend_to_l8.d ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/blend/lv_draw_sw_blend_to_l8.o ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/blend/lv_draw_sw_blend_to_l8.su ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/blend/lv_draw_sw_blend_to_rgb565.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/blend/lv_draw_sw_blend_to_rgb565.d ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/blend/lv_draw_sw_blend_to_rgb565.o ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/blend/lv_draw_sw_blend_to_rgb565.su ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/blend/lv_draw_sw_blend_to_rgb565_swapped.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/blend/lv_draw_sw_blend_to_rgb565_swapped.d ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/blend/lv_draw_sw_blend_to_rgb565_swapped.o ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/blend/lv_draw_sw_blend_to_rgb565_swapped.su ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/blend/lv_draw_sw_blend_to_rgb888.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/blend/lv_draw_sw_blend_to_rgb888.d ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/blend/lv_draw_sw_blend_to_rgb888.o ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/blend/lv_draw_sw_blend_to_rgb888.su

.PHONY: clean-Core-2f-Src-2f-lvgl-2d-v9-2e-6-2e-0-2d-lite-2f-src-2f-draw-2f-sw-2f-blend

