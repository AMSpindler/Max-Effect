################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/Src/lvgl-v9.6.0-lite/src/core/lv_group.c \
../Core/Src/lvgl-v9.6.0-lite/src/core/lv_obj.c \
../Core/Src/lvgl-v9.6.0-lite/src/core/lv_obj_class.c \
../Core/Src/lvgl-v9.6.0-lite/src/core/lv_obj_draw.c \
../Core/Src/lvgl-v9.6.0-lite/src/core/lv_obj_event.c \
../Core/Src/lvgl-v9.6.0-lite/src/core/lv_obj_id_builtin.c \
../Core/Src/lvgl-v9.6.0-lite/src/core/lv_obj_pos.c \
../Core/Src/lvgl-v9.6.0-lite/src/core/lv_obj_property.c \
../Core/Src/lvgl-v9.6.0-lite/src/core/lv_obj_scroll.c \
../Core/Src/lvgl-v9.6.0-lite/src/core/lv_obj_style.c \
../Core/Src/lvgl-v9.6.0-lite/src/core/lv_obj_style_gen.c \
../Core/Src/lvgl-v9.6.0-lite/src/core/lv_obj_tree.c \
../Core/Src/lvgl-v9.6.0-lite/src/core/lv_observer.c \
../Core/Src/lvgl-v9.6.0-lite/src/core/lv_refr.c 

OBJS += \
./Core/Src/lvgl-v9.6.0-lite/src/core/lv_group.o \
./Core/Src/lvgl-v9.6.0-lite/src/core/lv_obj.o \
./Core/Src/lvgl-v9.6.0-lite/src/core/lv_obj_class.o \
./Core/Src/lvgl-v9.6.0-lite/src/core/lv_obj_draw.o \
./Core/Src/lvgl-v9.6.0-lite/src/core/lv_obj_event.o \
./Core/Src/lvgl-v9.6.0-lite/src/core/lv_obj_id_builtin.o \
./Core/Src/lvgl-v9.6.0-lite/src/core/lv_obj_pos.o \
./Core/Src/lvgl-v9.6.0-lite/src/core/lv_obj_property.o \
./Core/Src/lvgl-v9.6.0-lite/src/core/lv_obj_scroll.o \
./Core/Src/lvgl-v9.6.0-lite/src/core/lv_obj_style.o \
./Core/Src/lvgl-v9.6.0-lite/src/core/lv_obj_style_gen.o \
./Core/Src/lvgl-v9.6.0-lite/src/core/lv_obj_tree.o \
./Core/Src/lvgl-v9.6.0-lite/src/core/lv_observer.o \
./Core/Src/lvgl-v9.6.0-lite/src/core/lv_refr.o 

C_DEPS += \
./Core/Src/lvgl-v9.6.0-lite/src/core/lv_group.d \
./Core/Src/lvgl-v9.6.0-lite/src/core/lv_obj.d \
./Core/Src/lvgl-v9.6.0-lite/src/core/lv_obj_class.d \
./Core/Src/lvgl-v9.6.0-lite/src/core/lv_obj_draw.d \
./Core/Src/lvgl-v9.6.0-lite/src/core/lv_obj_event.d \
./Core/Src/lvgl-v9.6.0-lite/src/core/lv_obj_id_builtin.d \
./Core/Src/lvgl-v9.6.0-lite/src/core/lv_obj_pos.d \
./Core/Src/lvgl-v9.6.0-lite/src/core/lv_obj_property.d \
./Core/Src/lvgl-v9.6.0-lite/src/core/lv_obj_scroll.d \
./Core/Src/lvgl-v9.6.0-lite/src/core/lv_obj_style.d \
./Core/Src/lvgl-v9.6.0-lite/src/core/lv_obj_style_gen.d \
./Core/Src/lvgl-v9.6.0-lite/src/core/lv_obj_tree.d \
./Core/Src/lvgl-v9.6.0-lite/src/core/lv_observer.d \
./Core/Src/lvgl-v9.6.0-lite/src/core/lv_refr.d 


# Each subdirectory must supply rules for building sources it contributes
Core/Src/lvgl-v9.6.0-lite/src/core/%.o Core/Src/lvgl-v9.6.0-lite/src/core/%.su Core/Src/lvgl-v9.6.0-lite/src/core/%.cyclo: ../Core/Src/lvgl-v9.6.0-lite/src/core/%.c Core/Src/lvgl-v9.6.0-lite/src/core/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DUSE_PWR_LDO_SUPPLY -DUSE_HAL_DRIVER -DSTM32H7A3xx -DARM_MATH_CM7 -c -I../Core/Inc -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Core/Inc/FFT-implementation-in-C-reduced" -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Core/Inc/UI_headers" -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Core/Inc/Audio_header" -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Core/Src/lvgl-v9.6.0-lite" -I../Drivers/STM32H7xx_HAL_Driver/Inc -I../Drivers/STM32H7xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32H7xx/Include -I../Drivers/CMSIS/Include -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Drivers/CMSIS_DSP/Include" -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Drivers/CMSIS_DSP/PrivateInclude" -O2 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Core-2f-Src-2f-lvgl-2d-v9-2e-6-2e-0-2d-lite-2f-src-2f-core

clean-Core-2f-Src-2f-lvgl-2d-v9-2e-6-2e-0-2d-lite-2f-src-2f-core:
	-$(RM) ./Core/Src/lvgl-v9.6.0-lite/src/core/lv_group.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/core/lv_group.d ./Core/Src/lvgl-v9.6.0-lite/src/core/lv_group.o ./Core/Src/lvgl-v9.6.0-lite/src/core/lv_group.su ./Core/Src/lvgl-v9.6.0-lite/src/core/lv_obj.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/core/lv_obj.d ./Core/Src/lvgl-v9.6.0-lite/src/core/lv_obj.o ./Core/Src/lvgl-v9.6.0-lite/src/core/lv_obj.su ./Core/Src/lvgl-v9.6.0-lite/src/core/lv_obj_class.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/core/lv_obj_class.d ./Core/Src/lvgl-v9.6.0-lite/src/core/lv_obj_class.o ./Core/Src/lvgl-v9.6.0-lite/src/core/lv_obj_class.su ./Core/Src/lvgl-v9.6.0-lite/src/core/lv_obj_draw.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/core/lv_obj_draw.d ./Core/Src/lvgl-v9.6.0-lite/src/core/lv_obj_draw.o ./Core/Src/lvgl-v9.6.0-lite/src/core/lv_obj_draw.su ./Core/Src/lvgl-v9.6.0-lite/src/core/lv_obj_event.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/core/lv_obj_event.d ./Core/Src/lvgl-v9.6.0-lite/src/core/lv_obj_event.o ./Core/Src/lvgl-v9.6.0-lite/src/core/lv_obj_event.su ./Core/Src/lvgl-v9.6.0-lite/src/core/lv_obj_id_builtin.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/core/lv_obj_id_builtin.d ./Core/Src/lvgl-v9.6.0-lite/src/core/lv_obj_id_builtin.o ./Core/Src/lvgl-v9.6.0-lite/src/core/lv_obj_id_builtin.su ./Core/Src/lvgl-v9.6.0-lite/src/core/lv_obj_pos.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/core/lv_obj_pos.d ./Core/Src/lvgl-v9.6.0-lite/src/core/lv_obj_pos.o ./Core/Src/lvgl-v9.6.0-lite/src/core/lv_obj_pos.su ./Core/Src/lvgl-v9.6.0-lite/src/core/lv_obj_property.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/core/lv_obj_property.d ./Core/Src/lvgl-v9.6.0-lite/src/core/lv_obj_property.o ./Core/Src/lvgl-v9.6.0-lite/src/core/lv_obj_property.su ./Core/Src/lvgl-v9.6.0-lite/src/core/lv_obj_scroll.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/core/lv_obj_scroll.d ./Core/Src/lvgl-v9.6.0-lite/src/core/lv_obj_scroll.o ./Core/Src/lvgl-v9.6.0-lite/src/core/lv_obj_scroll.su ./Core/Src/lvgl-v9.6.0-lite/src/core/lv_obj_style.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/core/lv_obj_style.d ./Core/Src/lvgl-v9.6.0-lite/src/core/lv_obj_style.o ./Core/Src/lvgl-v9.6.0-lite/src/core/lv_obj_style.su ./Core/Src/lvgl-v9.6.0-lite/src/core/lv_obj_style_gen.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/core/lv_obj_style_gen.d ./Core/Src/lvgl-v9.6.0-lite/src/core/lv_obj_style_gen.o ./Core/Src/lvgl-v9.6.0-lite/src/core/lv_obj_style_gen.su ./Core/Src/lvgl-v9.6.0-lite/src/core/lv_obj_tree.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/core/lv_obj_tree.d ./Core/Src/lvgl-v9.6.0-lite/src/core/lv_obj_tree.o ./Core/Src/lvgl-v9.6.0-lite/src/core/lv_obj_tree.su ./Core/Src/lvgl-v9.6.0-lite/src/core/lv_observer.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/core/lv_observer.d ./Core/Src/lvgl-v9.6.0-lite/src/core/lv_observer.o ./Core/Src/lvgl-v9.6.0-lite/src/core/lv_observer.su ./Core/Src/lvgl-v9.6.0-lite/src/core/lv_refr.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/core/lv_refr.d ./Core/Src/lvgl-v9.6.0-lite/src/core/lv_refr.o ./Core/Src/lvgl-v9.6.0-lite/src/core/lv_refr.su

.PHONY: clean-Core-2f-Src-2f-lvgl-2d-v9-2e-6-2e-0-2d-lite-2f-src-2f-core

