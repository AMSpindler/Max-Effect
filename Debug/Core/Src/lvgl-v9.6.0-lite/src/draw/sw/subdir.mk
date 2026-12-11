################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw.c \
../Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_arc.c \
../Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_blur.c \
../Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_border.c \
../Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_box_shadow.c \
../Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_fill.c \
../Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_grad.c \
../Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_img.c \
../Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_letter.c \
../Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_line.c \
../Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_mask.c \
../Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_mask_rect.c \
../Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_transform.c \
../Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_triangle.c \
../Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_vector.c 

OBJS += \
./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw.o \
./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_arc.o \
./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_blur.o \
./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_border.o \
./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_box_shadow.o \
./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_fill.o \
./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_grad.o \
./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_img.o \
./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_letter.o \
./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_line.o \
./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_mask.o \
./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_mask_rect.o \
./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_transform.o \
./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_triangle.o \
./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_vector.o 

C_DEPS += \
./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw.d \
./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_arc.d \
./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_blur.d \
./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_border.d \
./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_box_shadow.d \
./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_fill.d \
./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_grad.d \
./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_img.d \
./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_letter.d \
./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_line.d \
./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_mask.d \
./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_mask_rect.d \
./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_transform.d \
./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_triangle.d \
./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_vector.d 


# Each subdirectory must supply rules for building sources it contributes
Core/Src/lvgl-v9.6.0-lite/src/draw/sw/%.o Core/Src/lvgl-v9.6.0-lite/src/draw/sw/%.su Core/Src/lvgl-v9.6.0-lite/src/draw/sw/%.cyclo: ../Core/Src/lvgl-v9.6.0-lite/src/draw/sw/%.c Core/Src/lvgl-v9.6.0-lite/src/draw/sw/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DUSE_PWR_LDO_SUPPLY -DUSE_HAL_DRIVER -DSTM32H7A3xx -DARM_MATH_CM7 -c -I../Core/Inc -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Core/Inc/FFT-implementation-in-C-reduced" -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Core/Inc/UI_headers" -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Core/Inc/Audio_header" -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Core/Src/lvgl-v9.6.0-lite" -I../Drivers/STM32H7xx_HAL_Driver/Inc -I../Drivers/STM32H7xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32H7xx/Include -I../Drivers/CMSIS/Include -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Drivers/CMSIS_DSP/Include" -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Drivers/CMSIS_DSP/PrivateInclude" -O2 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Core-2f-Src-2f-lvgl-2d-v9-2e-6-2e-0-2d-lite-2f-src-2f-draw-2f-sw

clean-Core-2f-Src-2f-lvgl-2d-v9-2e-6-2e-0-2d-lite-2f-src-2f-draw-2f-sw:
	-$(RM) ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw.d ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw.o ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw.su ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_arc.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_arc.d ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_arc.o ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_arc.su ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_blur.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_blur.d ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_blur.o ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_blur.su ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_border.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_border.d ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_border.o ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_border.su ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_box_shadow.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_box_shadow.d ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_box_shadow.o ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_box_shadow.su ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_fill.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_fill.d ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_fill.o ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_fill.su ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_grad.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_grad.d ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_grad.o ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_grad.su ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_img.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_img.d ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_img.o ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_img.su ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_letter.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_letter.d ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_letter.o ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_letter.su ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_line.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_line.d ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_line.o ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_line.su ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_mask.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_mask.d ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_mask.o ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_mask.su ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_mask_rect.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_mask_rect.d ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_mask_rect.o ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_mask_rect.su ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_transform.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_transform.d ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_transform.o ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_transform.su ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_triangle.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_triangle.d ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_triangle.o ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_triangle.su ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_vector.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_vector.d ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_vector.o ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/lv_draw_sw_vector.su

.PHONY: clean-Core-2f-Src-2f-lvgl-2d-v9-2e-6-2e-0-2d-lite-2f-src-2f-draw-2f-sw

