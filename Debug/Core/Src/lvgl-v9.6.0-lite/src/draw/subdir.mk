################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw.c \
../Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw_3d.c \
../Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw_arc.c \
../Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw_blur.c \
../Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw_buf.c \
../Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw_image.c \
../Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw_label.c \
../Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw_line.c \
../Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw_mask.c \
../Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw_rect.c \
../Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw_triangle.c \
../Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw_utils.c \
../Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw_vector.c 

OBJS += \
./Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw.o \
./Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw_3d.o \
./Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw_arc.o \
./Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw_blur.o \
./Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw_buf.o \
./Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw_image.o \
./Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw_label.o \
./Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw_line.o \
./Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw_mask.o \
./Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw_rect.o \
./Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw_triangle.o \
./Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw_utils.o \
./Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw_vector.o 

C_DEPS += \
./Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw.d \
./Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw_3d.d \
./Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw_arc.d \
./Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw_blur.d \
./Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw_buf.d \
./Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw_image.d \
./Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw_label.d \
./Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw_line.d \
./Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw_mask.d \
./Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw_rect.d \
./Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw_triangle.d \
./Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw_utils.d \
./Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw_vector.d 


# Each subdirectory must supply rules for building sources it contributes
Core/Src/lvgl-v9.6.0-lite/src/draw/%.o Core/Src/lvgl-v9.6.0-lite/src/draw/%.su Core/Src/lvgl-v9.6.0-lite/src/draw/%.cyclo: ../Core/Src/lvgl-v9.6.0-lite/src/draw/%.c Core/Src/lvgl-v9.6.0-lite/src/draw/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DUSE_PWR_LDO_SUPPLY -DUSE_HAL_DRIVER -DSTM32H7A3xx -DARM_MATH_CM7 -c -I../Core/Inc -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Core/Inc/FFT-implementation-in-C-reduced" -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Core/Inc/UI_headers" -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Core/Inc/Audio_header" -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Core/Src/lvgl-v9.6.0-lite" -I../Drivers/STM32H7xx_HAL_Driver/Inc -I../Drivers/STM32H7xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32H7xx/Include -I../Drivers/CMSIS/Include -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Drivers/CMSIS_DSP/Include" -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Drivers/CMSIS_DSP/PrivateInclude" -O2 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Core-2f-Src-2f-lvgl-2d-v9-2e-6-2e-0-2d-lite-2f-src-2f-draw

clean-Core-2f-Src-2f-lvgl-2d-v9-2e-6-2e-0-2d-lite-2f-src-2f-draw:
	-$(RM) ./Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw.d ./Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw.o ./Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw.su ./Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw_3d.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw_3d.d ./Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw_3d.o ./Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw_3d.su ./Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw_arc.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw_arc.d ./Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw_arc.o ./Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw_arc.su ./Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw_blur.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw_blur.d ./Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw_blur.o ./Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw_blur.su ./Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw_buf.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw_buf.d ./Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw_buf.o ./Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw_buf.su ./Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw_image.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw_image.d ./Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw_image.o ./Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw_image.su ./Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw_label.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw_label.d ./Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw_label.o ./Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw_label.su ./Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw_line.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw_line.d ./Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw_line.o ./Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw_line.su ./Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw_mask.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw_mask.d ./Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw_mask.o ./Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw_mask.su ./Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw_rect.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw_rect.d ./Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw_rect.o ./Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw_rect.su ./Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw_triangle.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw_triangle.d ./Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw_triangle.o ./Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw_triangle.su ./Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw_utils.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw_utils.d ./Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw_utils.o ./Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw_utils.su ./Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw_vector.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw_vector.d ./Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw_vector.o ./Core/Src/lvgl-v9.6.0-lite/src/draw/lv_draw_vector.su

.PHONY: clean-Core-2f-Src-2f-lvgl-2d-v9-2e-6-2e-0-2d-lite-2f-src-2f-draw

