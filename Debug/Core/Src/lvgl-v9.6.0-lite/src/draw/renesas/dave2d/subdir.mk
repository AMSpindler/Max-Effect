################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/Src/lvgl-v9.6.0-lite/src/draw/renesas/dave2d/lv_draw_dave2d.c \
../Core/Src/lvgl-v9.6.0-lite/src/draw/renesas/dave2d/lv_draw_dave2d_arc.c \
../Core/Src/lvgl-v9.6.0-lite/src/draw/renesas/dave2d/lv_draw_dave2d_border.c \
../Core/Src/lvgl-v9.6.0-lite/src/draw/renesas/dave2d/lv_draw_dave2d_fill.c \
../Core/Src/lvgl-v9.6.0-lite/src/draw/renesas/dave2d/lv_draw_dave2d_image.c \
../Core/Src/lvgl-v9.6.0-lite/src/draw/renesas/dave2d/lv_draw_dave2d_label.c \
../Core/Src/lvgl-v9.6.0-lite/src/draw/renesas/dave2d/lv_draw_dave2d_line.c \
../Core/Src/lvgl-v9.6.0-lite/src/draw/renesas/dave2d/lv_draw_dave2d_mask_rectangle.c \
../Core/Src/lvgl-v9.6.0-lite/src/draw/renesas/dave2d/lv_draw_dave2d_triangle.c \
../Core/Src/lvgl-v9.6.0-lite/src/draw/renesas/dave2d/lv_draw_dave2d_utils.c 

OBJS += \
./Core/Src/lvgl-v9.6.0-lite/src/draw/renesas/dave2d/lv_draw_dave2d.o \
./Core/Src/lvgl-v9.6.0-lite/src/draw/renesas/dave2d/lv_draw_dave2d_arc.o \
./Core/Src/lvgl-v9.6.0-lite/src/draw/renesas/dave2d/lv_draw_dave2d_border.o \
./Core/Src/lvgl-v9.6.0-lite/src/draw/renesas/dave2d/lv_draw_dave2d_fill.o \
./Core/Src/lvgl-v9.6.0-lite/src/draw/renesas/dave2d/lv_draw_dave2d_image.o \
./Core/Src/lvgl-v9.6.0-lite/src/draw/renesas/dave2d/lv_draw_dave2d_label.o \
./Core/Src/lvgl-v9.6.0-lite/src/draw/renesas/dave2d/lv_draw_dave2d_line.o \
./Core/Src/lvgl-v9.6.0-lite/src/draw/renesas/dave2d/lv_draw_dave2d_mask_rectangle.o \
./Core/Src/lvgl-v9.6.0-lite/src/draw/renesas/dave2d/lv_draw_dave2d_triangle.o \
./Core/Src/lvgl-v9.6.0-lite/src/draw/renesas/dave2d/lv_draw_dave2d_utils.o 

C_DEPS += \
./Core/Src/lvgl-v9.6.0-lite/src/draw/renesas/dave2d/lv_draw_dave2d.d \
./Core/Src/lvgl-v9.6.0-lite/src/draw/renesas/dave2d/lv_draw_dave2d_arc.d \
./Core/Src/lvgl-v9.6.0-lite/src/draw/renesas/dave2d/lv_draw_dave2d_border.d \
./Core/Src/lvgl-v9.6.0-lite/src/draw/renesas/dave2d/lv_draw_dave2d_fill.d \
./Core/Src/lvgl-v9.6.0-lite/src/draw/renesas/dave2d/lv_draw_dave2d_image.d \
./Core/Src/lvgl-v9.6.0-lite/src/draw/renesas/dave2d/lv_draw_dave2d_label.d \
./Core/Src/lvgl-v9.6.0-lite/src/draw/renesas/dave2d/lv_draw_dave2d_line.d \
./Core/Src/lvgl-v9.6.0-lite/src/draw/renesas/dave2d/lv_draw_dave2d_mask_rectangle.d \
./Core/Src/lvgl-v9.6.0-lite/src/draw/renesas/dave2d/lv_draw_dave2d_triangle.d \
./Core/Src/lvgl-v9.6.0-lite/src/draw/renesas/dave2d/lv_draw_dave2d_utils.d 


# Each subdirectory must supply rules for building sources it contributes
Core/Src/lvgl-v9.6.0-lite/src/draw/renesas/dave2d/%.o Core/Src/lvgl-v9.6.0-lite/src/draw/renesas/dave2d/%.su Core/Src/lvgl-v9.6.0-lite/src/draw/renesas/dave2d/%.cyclo: ../Core/Src/lvgl-v9.6.0-lite/src/draw/renesas/dave2d/%.c Core/Src/lvgl-v9.6.0-lite/src/draw/renesas/dave2d/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DUSE_PWR_LDO_SUPPLY -DUSE_HAL_DRIVER -DSTM32H7A3xx -DARM_MATH_CM7 -c -I../Core/Inc -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Core/Inc/FFT-implementation-in-C-reduced" -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Core/Inc/UI_headers" -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Core/Inc/Audio_header" -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Core/Src/lvgl-v9.6.0-lite" -I../Drivers/STM32H7xx_HAL_Driver/Inc -I../Drivers/STM32H7xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32H7xx/Include -I../Drivers/CMSIS/Include -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Drivers/CMSIS_DSP/Include" -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Drivers/CMSIS_DSP/PrivateInclude" -O2 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Core-2f-Src-2f-lvgl-2d-v9-2e-6-2e-0-2d-lite-2f-src-2f-draw-2f-renesas-2f-dave2d

clean-Core-2f-Src-2f-lvgl-2d-v9-2e-6-2e-0-2d-lite-2f-src-2f-draw-2f-renesas-2f-dave2d:
	-$(RM) ./Core/Src/lvgl-v9.6.0-lite/src/draw/renesas/dave2d/lv_draw_dave2d.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/draw/renesas/dave2d/lv_draw_dave2d.d ./Core/Src/lvgl-v9.6.0-lite/src/draw/renesas/dave2d/lv_draw_dave2d.o ./Core/Src/lvgl-v9.6.0-lite/src/draw/renesas/dave2d/lv_draw_dave2d.su ./Core/Src/lvgl-v9.6.0-lite/src/draw/renesas/dave2d/lv_draw_dave2d_arc.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/draw/renesas/dave2d/lv_draw_dave2d_arc.d ./Core/Src/lvgl-v9.6.0-lite/src/draw/renesas/dave2d/lv_draw_dave2d_arc.o ./Core/Src/lvgl-v9.6.0-lite/src/draw/renesas/dave2d/lv_draw_dave2d_arc.su ./Core/Src/lvgl-v9.6.0-lite/src/draw/renesas/dave2d/lv_draw_dave2d_border.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/draw/renesas/dave2d/lv_draw_dave2d_border.d ./Core/Src/lvgl-v9.6.0-lite/src/draw/renesas/dave2d/lv_draw_dave2d_border.o ./Core/Src/lvgl-v9.6.0-lite/src/draw/renesas/dave2d/lv_draw_dave2d_border.su ./Core/Src/lvgl-v9.6.0-lite/src/draw/renesas/dave2d/lv_draw_dave2d_fill.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/draw/renesas/dave2d/lv_draw_dave2d_fill.d ./Core/Src/lvgl-v9.6.0-lite/src/draw/renesas/dave2d/lv_draw_dave2d_fill.o ./Core/Src/lvgl-v9.6.0-lite/src/draw/renesas/dave2d/lv_draw_dave2d_fill.su ./Core/Src/lvgl-v9.6.0-lite/src/draw/renesas/dave2d/lv_draw_dave2d_image.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/draw/renesas/dave2d/lv_draw_dave2d_image.d ./Core/Src/lvgl-v9.6.0-lite/src/draw/renesas/dave2d/lv_draw_dave2d_image.o ./Core/Src/lvgl-v9.6.0-lite/src/draw/renesas/dave2d/lv_draw_dave2d_image.su ./Core/Src/lvgl-v9.6.0-lite/src/draw/renesas/dave2d/lv_draw_dave2d_label.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/draw/renesas/dave2d/lv_draw_dave2d_label.d ./Core/Src/lvgl-v9.6.0-lite/src/draw/renesas/dave2d/lv_draw_dave2d_label.o ./Core/Src/lvgl-v9.6.0-lite/src/draw/renesas/dave2d/lv_draw_dave2d_label.su ./Core/Src/lvgl-v9.6.0-lite/src/draw/renesas/dave2d/lv_draw_dave2d_line.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/draw/renesas/dave2d/lv_draw_dave2d_line.d ./Core/Src/lvgl-v9.6.0-lite/src/draw/renesas/dave2d/lv_draw_dave2d_line.o ./Core/Src/lvgl-v9.6.0-lite/src/draw/renesas/dave2d/lv_draw_dave2d_line.su ./Core/Src/lvgl-v9.6.0-lite/src/draw/renesas/dave2d/lv_draw_dave2d_mask_rectangle.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/draw/renesas/dave2d/lv_draw_dave2d_mask_rectangle.d ./Core/Src/lvgl-v9.6.0-lite/src/draw/renesas/dave2d/lv_draw_dave2d_mask_rectangle.o ./Core/Src/lvgl-v9.6.0-lite/src/draw/renesas/dave2d/lv_draw_dave2d_mask_rectangle.su ./Core/Src/lvgl-v9.6.0-lite/src/draw/renesas/dave2d/lv_draw_dave2d_triangle.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/draw/renesas/dave2d/lv_draw_dave2d_triangle.d ./Core/Src/lvgl-v9.6.0-lite/src/draw/renesas/dave2d/lv_draw_dave2d_triangle.o ./Core/Src/lvgl-v9.6.0-lite/src/draw/renesas/dave2d/lv_draw_dave2d_triangle.su ./Core/Src/lvgl-v9.6.0-lite/src/draw/renesas/dave2d/lv_draw_dave2d_utils.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/draw/renesas/dave2d/lv_draw_dave2d_utils.d ./Core/Src/lvgl-v9.6.0-lite/src/draw/renesas/dave2d/lv_draw_dave2d_utils.o ./Core/Src/lvgl-v9.6.0-lite/src/draw/renesas/dave2d/lv_draw_dave2d_utils.su

.PHONY: clean-Core-2f-Src-2f-lvgl-2d-v9-2e-6-2e-0-2d-lite-2f-src-2f-draw-2f-renesas-2f-dave2d

