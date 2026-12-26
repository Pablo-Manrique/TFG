from typing import Optional
from fastapi import FastAPI, HTTPException
from fastapi.middleware.cors import CORSMiddleware
from fastapi.middleware.cors import CORSMiddleware
from simulaciones import ejecutar_simulacion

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
    datos_n1m = ejecutar_simulacion(modelo, configuracion)
    if datos_n1m is None:
        raise HTTPException(status_code=500, detail="Error al ejecutar la simulación. Verifica que el ejecutable exista.")

    # TODO: Si queremos mandar una respuesta de un modelo "muerto": 422 Unprocessable Content.
    # TODO: Comprobar qué devuelve un modelo "muerto"

    return datos_n1m