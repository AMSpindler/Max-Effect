################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/Src/lvgl-v9.6.0-lite/src/draw/sifli/epic/lv_draw_buf_sifli_epic.c \
../Core/Src/lvgl-v9.6.0-lite/src/draw/sifli/epic/lv_draw_sifli_epic.c \
../Core/Src/lvgl-v9.6.0-lite/src/draw/sifli/epic/lv_draw_sifli_epic_border.c \
../Core/Src/lvgl-v9.6.0-lite/src/draw/sifli/epic/lv_draw_sifli_epic_fill.c \
../Core/Src/lvgl-v9.6.0-lite/src/draw/sifli/epic/lv_draw_sifli_epic_img.c \
../Core/Src/lvgl-v9.6.0-lite/src/draw/sifli/epic/lv_draw_sifli_epic_label.c \
../Core/Src/lvgl-v9.6.0-lite/src/draw/sifli/epic/lv_draw_sifli_epic_layer.c \
../Core/Src/lvgl-v9.6.0-lite/src/draw/sifli/epic/lv_sifli_epic_cfg.c \
../Core/Src/lvgl-v9.6.0-lite/src/draw/sifli/epic/lv_sifli_epic_osa.c \
../Core/Src/lvgl-v9.6.0-lite/src/draw/sifli/epic/lv_sifli_epic_utils.c 

OBJS += \
./Core/Src/lvgl-v9.6.0-lite/src/draw/sifli/epic/lv_draw_buf_sifli_epic.o \
./Core/Src/lvgl-v9.6.0-lite/src/draw/sifli/epic/lv_draw_sifli_epic.o \
./Core/Src/lvgl-v9.6.0-lite/src/draw/sifli/epic/lv_draw_sifli_epic_border.o \
./Core/Src/lvgl-v9.6.0-lite/src/draw/sifli/epic/lv_draw_sifli_epic_fill.o \
./Core/Src/lvgl-v9.6.0-lite/src/draw/sifli/epic/lv_draw_sifli_epic_img.o \
./Core/Src/lvgl-v9.6.0-lite/src/draw/sifli/epic/lv_draw_sifli_epic_label.o \
./Core/Src/lvgl-v9.6.0-lite/src/draw/sifli/epic/lv_draw_sifli_epic_layer.o \
./Core/Src/lvgl-v9.6.0-lite/src/draw/sifli/epic/lv_sifli_epic_cfg.o \
./Core/Src/lvgl-v9.6.0-lite/src/draw/sifli/epic/lv_sifli_epic_osa.o \
./Core/Src/lvgl-v9.6.0-lite/src/draw/sifli/epic/lv_sifli_epic_utils.o 

C_DEPS += \
./Core/Src/lvgl-v9.6.0-lite/src/draw/sifli/epic/lv_draw_buf_sifli_epic.d \
./Core/Src/lvgl-v9.6.0-lite/src/draw/sifli/epic/lv_draw_sifli_epic.d \
./Core/Src/lvgl-v9.6.0-lite/src/draw/sifli/epic/lv_draw_sifli_epic_border.d \
./Core/Src/lvgl-v9.6.0-lite/src/draw/sifli/epic/lv_draw_sifli_epic_fill.d \
./Core/Src/lvgl-v9.6.0-lite/src/draw/sifli/epic/lv_draw_sifli_epic_img.d \
./Core/Src/lvgl-v9.6.0-lite/src/draw/sifli/epic/lv_draw_sifli_epic_label.d \
./Core/Src/lvgl-v9.6.0-lite/src/draw/sifli/epic/lv_draw_sifli_epic_layer.d \
./Core/Src/lvgl-v9.6.0-lite/src/draw/sifli/epic/lv_sifli_epic_cfg.d \
./Core/Src/lvgl-v9.6.0-lite/src/draw/sifli/epic/lv_sifli_epic_osa.d \
./Core/Src/lvgl-v9.6.0-lite/src/draw/sifli/epic/lv_sifli_epic_utils.d 


# Each subdirectory must supply rules for building sources it contributes
Core/Src/lvgl-v9.6.0-lite/src/draw/sifli/epic/%.o Core/Src/lvgl-v9.6.0-lite/src/draw/sifli/epic/%.su Core/Src/lvgl-v9.6.0-lite/src/draw/sifli/epic/%.cyclo: ../Core/Src/lvgl-v9.6.0-lite/src/draw/sifli/epic/%.c Core/Src/lvgl-v9.6.0-lite/src/draw/sifli/epic/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DUSE_PWR_LDO_SUPPLY -DUSE_HAL_DRIVER -DSTM32H7A3xx -DARM_MATH_CM7 -c -I../Core/Inc -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Core/Inc/FFT-implementation-in-C-reduced" -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Core/Inc/UI_headers" -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Core/Inc/Audio_header" -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Core/Src/lvgl-v9.6.0-lite" -I../Drivers/STM32H7xx_HAL_Driver/Inc -I../Drivers/STM32H7xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32H7xx/Include -I../Drivers/CMSIS/Include -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Drivers/CMSIS_DSP/Include" -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Drivers/CMSIS_DSP/PrivateInclude" -O2 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Core-2f-Src-2f-lvgl-2d-v9-2e-6-2e-0-2d-lite-2f-src-2f-draw-2f-sifli-2f-epic

clean-Core-2f-Src-2f-lvgl-2d-v9-2e-6-2e-0-2d-lite-2f-src-2f-draw-2f-sifli-2f-epic:
	-$(RM) ./Core/Src/lvgl-v9.6.0-lite/src/draw/sifli/epic/lv_draw_buf_sifli_epic.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/draw/sifli/epic/lv_draw_buf_sifli_epic.d ./Core/Src/lvgl-v9.6.0-lite/src/draw/sifli/epic/lv_draw_buf_sifli_epic.o ./Core/Src/lvgl-v9.6.0-lite/src/draw/sifli/epic/lv_draw_buf_sifli_epic.su ./Core/Src/lvgl-v9.6.0-lite/src/draw/sifli/epic/lv_draw_sifli_epic.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/draw/sifli/epic/lv_draw_sifli_epic.d ./Core/Src/lvgl-v9.6.0-lite/src/draw/sifli/epic/lv_draw_sifli_epic.o ./Core/Src/lvgl-v9.6.0-lite/src/draw/sifli/epic/lv_draw_sifli_epic.su ./Core/Src/lvgl-v9.6.0-lite/src/draw/sifli/epic/lv_draw_sifli_epic_border.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/draw/sifli/epic/lv_draw_sifli_epic_border.d ./Core/Src/lvgl-v9.6.0-lite/src/draw/sifli/epic/lv_draw_sifli_epic_border.o ./Core/Src/lvgl-v9.6.0-lite/src/draw/sifli/epic/lv_draw_sifli_epic_border.su ./Core/Src/lvgl-v9.6.0-lite/src/draw/sifli/epic/lv_draw_sifli_epic_fill.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/draw/sifli/epic/lv_draw_sifli_epic_fill.d ./Core/Src/lvgl-v9.6.0-lite/src/draw/sifli/epic/lv_draw_sifli_epic_fill.o ./Core/Src/lvgl-v9.6.0-lite/src/draw/sifli/epic/lv_draw_sifli_epic_fill.su ./Core/Src/lvgl-v9.6.0-lite/src/draw/sifli/epic/lv_draw_sifli_epic_img.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/draw/sifli/epic/lv_draw_sifli_epic_img.d ./Core/Src/lvgl-v9.6.0-lite/src/draw/sifli/epic/lv_draw_sifli_epic_img.o ./Core/Src/lvgl-v9.6.0-lite/src/draw/sifli/epic/lv_draw_sifli_epic_img.su ./Core/Src/lvgl-v9.6.0-lite/src/draw/sifli/epic/lv_draw_sifli_epic_label.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/draw/sifli/epic/lv_draw_sifli_epic_label.d ./Core/Src/lvgl-v9.6.0-lite/src/draw/sifli/epic/lv_draw_sifli_epic_label.o ./Core/Src/lvgl-v9.6.0-lite/src/draw/sifli/epic/lv_draw_sifli_epic_label.su ./Core/Src/lvgl-v9.6.0-lite/src/draw/sifli/epic/lv_draw_sifli_epic_layer.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/draw/sifli/epic/lv_draw_sifli_epic_layer.d ./Core/Src/lvgl-v9.6.0-lite/src/draw/sifli/epic/lv_draw_sifli_epic_layer.o ./Core/Src/lvgl-v9.6.0-lite/src/draw/sifli/epic/lv_draw_sifli_epic_layer.su ./Core/Src/lvgl-v9.6.0-lite/src/draw/sifli/epic/lv_sifli_epic_cfg.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/draw/sifli/epic/lv_sifli_epic_cfg.d ./Core/Src/lvgl-v9.6.0-lite/src/draw/sifli/epic/lv_sifli_epic_cfg.o ./Core/Src/lvgl-v9.6.0-lite/src/draw/sifli/epic/lv_sifli_epic_cfg.su ./Core/Src/lvgl-v9.6.0-lite/src/draw/sifli/epic/lv_sifli_epic_osa.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/draw/sifli/epic/lv_sifli_epic_osa.d ./Core/Src/lvgl-v9.6.0-lite/src/draw/sifli/epic/lv_sifli_epic_osa.o ./Core/Src/lvgl-v9.6.0-lite/src/draw/sifli/epic/lv_sifli_epic_osa.su ./Core/Src/lvgl-v9.6.0-lite/src/draw/sifli/epic/lv_sifli_epic_utils.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/draw/sifli/epic/lv_sifli_epic_utils.d ./Core/Src/lvgl-v9.6.0-lite/src/draw/sifli/epic/lv_sifli_epic_utils.o ./Core/Src/lvgl-v9.6.0-lite/src/draw/sifli/epic/lv_sifli_epic_utils.su

.PHONY: clean-Core-2f-Src-2f-lvgl-2d-v9-2e-6-2e-0-2d-lite-2f-src-2f-draw-2f-sifli-2f-epic

