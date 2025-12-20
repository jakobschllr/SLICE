# plan.md: SLICE (Semantic Low-latency Inference Cache Engine)

## 1. Spezifikation: Was ist slice?
slice ist ein **High-Performance Semantic Router**. Er fungiert als intelligente, hardware-nahe Zwischenschicht für RAG-Systeme (Retrieval-Augmented Generation). Das Tool entscheidet in Mikrosekunden, ob eine Anfrage teuer an ein Cloud-LLM gesendet werden muss oder ob sie lokal durch einen handoptimierten C-Kern aus einem semantischen Cache beantwortet werden kann.

* **Problem:** Hohe API-Kosten und Latenzen durch redundante oder triviale LLM-Anfragen.
* **Lösung:** Ein hybrider Ansatz aus Hardware-naher Optimierung (**C/SIMD**) für den Vektor-Vergleich und intelligenter Routing-Logik (**SLM**) auf Applikationsebene.



---

## 2. Modul-Architektur

| Modul | Technologie | Funktion |
| :--- | :--- | :--- |
| **`slice-core`** | C / AVX2 / AVX-512 | Mathematischer Kern: Berechnet Cosinus-Ähnlichkeit/L2-Distanz direkt auf CPU-Registern mittels SIMD. |
| **`slice-mem`** | C (mmap) | Speicher-Management: Nutzt Memory-Mapped Files für Zero-Copy Zugriff auf große Vektor-Indizes ohne RAM-Overhead. |
| **`slice-bridge`** | PyBind11 / C++ | Die Brücke: Exponiert die C-Performance als native, einfach zu installierende Python-Bibliothek. |
| **`slice-router`** | Python / SLM | Die Intelligenz: Ein lokales "Small Language Model" (z.B. Llama-3.2-1B) klassifiziert die Query-Intention. |
| **`slice-obs`** | Langfuse API | Observability: Protokolliert Performance-Metriken (Latenz-Delta) und Kosteneinsparungen. |

---

## 3. Competitive Edge: Smart Routing & SIMD
Im Gegensatz zu Standard-Lösungen bietet slice zwei entscheidende Vorteile:

1.  **SIMD-Accelerated Comparison:** Während Python-Loops für Vektorvergleiche langsam sind, verarbeitet `slice-core` mehrere Datenpunkte pro Taktzyklus. Das ist das Niveau, auf dem Engines wie **Qdrant** operieren.
2.  **SLM-Evaluator:** Ein integriertes lokales Modell entscheidet, ob eine Query "cache-würdig" ist. Dies verhindert "Cache-Pollution" durch unbrauchbare Einträge und erhöht die Trefferquote bei semantisch ähnlichen, aber syntaktisch unterschiedlichen Fragen.



---

## 4. Ressourcen & Deep Dive

### Technische Dokumentation & Kurse
* **SIMD Programming:** [Intro to SIMD Programming](https://ftp.cvut.cz/kernel/people/geoff/cell/ps3-linux-docs/CellProgrammingTutorial/BasicsOfSIMDProgramming.html)
* **PyBind11:** [Official Documentation](https://pybind11.readthedocs.io/) – Best Practices für C++/Python Bindings.

### Academic & Industry Insights
* **HNSW Paper:** [Efficient and robust approximate nearest neighbor search](https://arxiv.org/abs/1603.09320) – Grundlage moderner Vektordatenbanken; https://www.youtube.com/watch?v=usiIND5vUBU
* **Database Internals:** [Modern B-Tree Techniques](https://db.in.tum.de/~graefe/pubs/modern_b_tree_techniques.pdf) – Für Verständnis von Speicherlayout und Indexing.
* **RAG Optimization:** [Nir Diamant's RAG Techniques](https://github.com/NirDiamant/RAG_Techniques) – Inspiration für komplexe RAG-Workflows.

---

## 5. Notizen
* AVX2: SIMD Implementierung für x86 intel / AMD Prozessoren; arbeitet mit 256-Bit (für z.B. 8 Float je 32 Bit oder 4 Double je 64 Bit)
* Speicherung der Vektoren für die Gecachten LLM Antworten über mmap als binary auf der Festplatte gespeichert; dafür gibt es einen Systemcall für mmap
* Die Vektoren im Cache werden dann von der c-engine an die Python-Schicht zurückgegeben und dort zu konkreten Strings gemapped
* embedding passiert in der Python Schicht, d.h. slice erhält den Query als Vektor; im Cache 


### Architecture Überlegungen
Data structure: CacheIndex mit
Methoden:
- constuktor: creates new hnsw data structure
- destruktor
- hnsw_search(query_vector): searches matching vector in cache by traversing the hnsw graph
- float calculate_similarity(vec1, vec2)
- add_embedding(embed_vector) --> saves new vector to cache; choose random top layer; find position using hnsw; we need a constant that defines the maximum amount of edges each node can have; once this limit is reached, an existing edge to the next vector with the largest distance is removed
- delete_index() --> deletes whole index

Attribute:
- int: dim, verschiedene Objektinstanzen für verschiedene Vektordimensionen; wichtig: Padding der Vektoren auf Vielfache von 8, den AVX2 arbeitet immer mit 8 Floats parallel


- 


We will use multiple Indexes, that last for a few hours, before each index is completely deleted and replaced with an empty on



### Offen

---

## 6. Grober Ablaufplan

1.  **Woche 1-2:** Entwicklung von `slice-core` (C). Fokus auf AVX2-Implementierung der Distanzmetriken.
2.  **Woche 3:** Implementierung von `slice-mem`. Vektoren via `mmap` persistent machen und effizient laden.
3.  **Woche 4:** Bau der `slice-bridge`. Python-Interface erstellen und Benchmarks gegen `scipy.spatial.distance` fahren.
4.  **Woche 5:** Integration der Routing-Logik (Python) und Anbindung an ein lokales SLM via `llama-cpp-python`.
5.  **Woche 6:** Finalisierung der **Langfuse**-Integration und Erstellung eines aussagekräftigen `BENCHMARKS.md`.