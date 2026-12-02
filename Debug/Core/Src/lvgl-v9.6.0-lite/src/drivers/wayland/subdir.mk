################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland.c \
../Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland_backend.c \
../Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland_backend_dmabuf.c \
../Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland_backend_egl.c \
../Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland_backend_g2d.c \
../Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland_backend_shm.c \
../Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland_dmabuf.c \
../Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland_keyboard.c \
../Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland_pointer.c \
../Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland_seat.c \
../Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland_touch.c \
../Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland_window.c \
../Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland_xdg_shell.c 

OBJS += \
./Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland.o \
./Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland_backend.o \
./Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland_backend_dmabuf.o \
./Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland_backend_egl.o \
./Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland_backend_g2d.o \
./Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland_backend_shm.o \
./Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland_dmabuf.o \
./Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland_keyboard.o \
./Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland_pointer.o \
./Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland_seat.o \
./Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland_touch.o \
./Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland_window.o \
./Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland_xdg_shell.o 

C_DEPS += \
./Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland.d \
./Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland_backend.d \
./Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland_backend_dmabuf.d \
./Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland_backend_egl.d \
./Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland_backend_g2d.d \
./Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland_backend_shm.d \
./Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland_dmabuf.d \
./Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland_keyboard.d \
./Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland_pointer.d \
./Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland_seat.d \
./Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland_touch.d \
./Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland_window.d \
./Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland_xdg_shell.d 


# Each subdirectory must supply rules for building sources it contributes
Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/%.o Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/%.su Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/%.cyclo: ../Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/%.c Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DUSE_PWR_LDO_SUPPLY -DUSE_HAL_DRIVER -DSTM32H7A3xx -DARM_MATH_CM7 -c -I../Core/Inc -I"/Users/ewan/STM32CubeIDE/workspace_1.19.0/Max_Effect_H7_1.1/Core/Inc/FFT-implementation-in-C-reduced" -I"/Users/ewan/STM32CubeIDE/workspace_1.19.0/Max_Effect_H7_1.1/Core/Inc/UI_headers" -I"/Users/ewan/STM32CubeIDE/workspace_1.19.0/Max_Effect_H7_1.1/Core/Inc/Audio_header" -I"/Users/ewan/STM32CubeIDE/workspace_1.19.0/Max_Effect_H7_1.1/Core/Src/lvgl-v9.6.0-lite" -I../Drivers/STM32H7xx_HAL_Driver/Inc -I../Drivers/STM32H7xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32H7xx/Include -I../Drivers/CMSIS/Include -I"/Users/ewan/STM32CubeIDE/workspace_1.19.0/Max_Effect_H7_1.1/Drivers/CMSIS_DSP/Include" -I"/Users/ewan/STM32CubeIDE/workspace_1.19.0/Max_Effect_H7_1.1/Drivers/CMSIS_DSP/PrivateInclude" -O2 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Core-2f-Src-2f-lvgl-2d-v9-2e-6-2e-0-2d-lite-2f-src-2f-drivers-2f-wayland

clean-Core-2f-Src-2f-lvgl-2d-v9-2e-6-2e-0-2d-lite-2f-src-2f-drivers-2f-wayland:
	-$(RM) ./Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland.d ./Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland.o ./Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland.su ./Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland_backend.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland_backend.d ./Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland_backend.o ./Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland_backend.su ./Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland_backend_dmabuf.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland_backend_dmabuf.d ./Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland_backend_dmabuf.o ./Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland_backend_dmabuf.su ./Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland_backend_egl.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland_backend_egl.d ./Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland_backend_egl.o ./Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland_backend_egl.su ./Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland_backend_g2d.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland_backend_g2d.d ./Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland_backend_g2d.o ./Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland_backend_g2d.su ./Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland_backend_shm.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland_backend_shm.d ./Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland_backend_shm.o ./Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland_backend_shm.su ./Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland_dmabuf.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland_dmabuf.d ./Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland_dmabuf.o ./Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland_dmabuf.su ./Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland_keyboard.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland_keyboard.d ./Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland_keyboard.o ./Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland_keyboard.su ./Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland_pointer.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland_pointer.d ./Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland_pointer.o ./Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland_pointer.su ./Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland_seat.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland_seat.d ./Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland_seat.o ./Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland_seat.su ./Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland_touch.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland_touch.d ./Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland_touch.o ./Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland_touch.su ./Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland_window.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland_window.d ./Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland_window.o ./Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland_window.su ./Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland_xdg_shell.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland_xdg_shell.d ./Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland_xdg_shell.o ./Core/Src/lvgl-v9.6.0-lite/src/drivers/wayland/lv_wayland_xdg_shell.su

.PHONY: clean-Core-2f-Src-2f-lvgl-2d-v9-2e-6-2e-0-2d-lite-2f-src-2f-drivers-2f-wayland

