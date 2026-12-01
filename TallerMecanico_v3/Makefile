CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -MMD -MP

ifeq ($(OS),Windows_NT)
    TARGET = main.exe
else
    TARGET = main
endif

SRCS = main.cpp \
       interfaz/Interfaz.cpp \
       persistencia/GestorArchivos.cpp \
       taller/Taller.cpp \
       taller/OperacionesTaller.cpp \
       taller/OperacionesReportes.cpp \
       vehiculos/Vehiculo.cpp \
       vehiculos/OperacionesVehiculos.cpp \
       mecanicos/Mecanico.cpp \
       mecanicos/OperacionesMecanicos.cpp \
       repuestos/Repuesto.cpp \
       repuestos/OperacionesRepuestos.cpp \
       ordenes/DetalleOrden.cpp \
       ordenes/OrdenServicio.cpp \
       ordenes/OperacionesOrdenes.cpp \
       utilidades/Validaciones.cpp \
       utilidades/Formatos.cpp

OBJS = $(SRCS:.cpp=.o)
DEPS = $(SRCS:.cpp=.d)

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

ifeq ($(OS),Windows_NT)
clean:
	powershell -NoProfile -Command '$$files = "$(OBJS) $(DEPS) $(TARGET)".Split(" "); foreach ($$file in $$files) { if (Test-Path -LiteralPath $$file) { Remove-Item -LiteralPath $$file -Force -ErrorAction Stop } }'
else
clean:
	$(RM) $(OBJS) $(DEPS) $(TARGET)
endif

-include $(DEPS)
