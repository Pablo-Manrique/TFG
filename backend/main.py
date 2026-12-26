from typing import Optional
from fastapi import FastAPI, HTTPException
from fastapi.middleware.cors import CORSMiddleware
from fastapi.middleware.cors import CORSMiddleware
from simulaciones import ejecutar_simulacion, ErrorParametros

app = FastAPI(title="API de Simulación")

# Configuracion de CORS para acceso desde frontend en local
app.add_middleware(
    CORSMiddleware,
    allow_origins=[
        "http://localhost:5173",
        "http://127.0.0.1:5173",
    ],
    allow_credentials=True,
    allow_methods=["*"],
    allow_headers=["*"],
)

# Llamada POST para que se pueda usar el body
@app.post("/simular/{modelo}")
def lanzar_neurona(modelo: str, configuracion: Optional[dict[str, float | str]]):
    try:
        datos_n1m = ejecutar_simulacion(modelo, configuracion)
        if datos_n1m is None:
            raise HTTPException(status_code=500, detail="Error al ejecutar la simulación. Verifica que el ejecutable exista.")
    except ErrorParametros:
        raise HTTPException(status_code=422, detail="Alguno de los parámetros modificados ha provocado la divergencia del modelo. Prueba con otros valores.")

    return datos_n1m