#include <iostream>
#include <initializer_list>
#include <stdexcept>

template <typename VertexType, typename EdgeType = int>
class Graph {
private:
    struct Vertex;
    struct Edge;

    struct Vertex {
        VertexType data;
        Edge* edges_out;  // Список исходящих рёбер
        Vertex* next;
        
        Vertex(const VertexType& value) : data(value), edges_out(nullptr), next(nullptr) {}
    };

    struct Edge {
        Vertex* target;
        EdgeType weight;
        Edge* next;
        
        Edge(Vertex* target, const EdgeType& weight) : target(target), weight(weight), next(nullptr) {}
    };

    Vertex* vertices;  // Список вершин
    size_t vertex_count;
    size_t edge_count;

public:
    // Итератор для вершин
    class VertexIterator {
    private:
        Vertex* current;
    public:
        VertexIterator(Vertex* vertex) : current(vertex) {}
        
        VertexIterator& operator++() {
            if (current) current = current->next;
            return *this;
        }
        
        bool operator!=(const VertexIterator& other) const {
            return current != other.current;
        }
        
        VertexType& operator*() {
            return current->data;
        }
    };

    // Итератор для рёбер
    class EdgeIterator {
    private:
        Edge* current;
    public:
        EdgeIterator(Edge* edge) : current(edge) {}
        
        EdgeIterator& operator++() {
            if (current) current = current->next;
            return *this;
        }
        
        bool operator!=(const EdgeIterator& other) const {
            return current != other.current;
        }
        
        std::pair<VertexType, EdgeType> operator*() {
            return {current->target->data, current->weight};
        }
    };

    // Конструкторы
    Graph() : vertices(nullptr), vertex_count(0), edge_count(0) {}
    
    Graph(std::initializer_list<VertexType> init_vertices) : Graph() {
        for (const auto& v : init_vertices) {
            add_vertex(v);
        }
    }
    
    // Деструктор
    ~Graph() {
        clear();
    }
    
    // Копирование и перемещение
    Graph(const Graph& other) : Graph() {
        // Сначала создаём все вершины и сохраняем соответствие старых и новых вершин
        Vertex* temp = other.vertices;
        Vertex** copy_map = new Vertex*[other.vertex_count];
        size_t i = 0;
        
        while (temp) {
            add_vertex(temp->data);
            copy_map[i++] = vertices; // vertices указывает на только что добавленную вершину
            temp = temp->next;
        }
        
        // Теперь копируем рёбра
        temp = other.vertices;
        i = 0;
        while (temp) {
            Edge* edge_temp = temp->edges_out;
            while (edge_temp) {
                // Находим индекс целевой вершины в исходном графе
                size_t target_index = 0;
                Vertex* t = other.vertices;
                while (t != edge_temp->target) {
                    t = t->next;
                    target_index++;
                }
                
                // Добавляем ребро между соответствующими вершинами в новом графе
                add_edge(copy_map[i]->data, copy_map[target_index]->data, edge_temp->weight);
                
                edge_temp = edge_temp->next;
            }
            temp = temp->next;
            i++;
        }
        
        delete[] copy_map;
    }
    
    Graph& operator=(const Graph& other) {
        if (this != &other) {
            clear();
            Graph temp(other);
            swap(temp);
        }
        return *this;
    }
    
    Graph(Graph&& other) noexcept : vertices(other.vertices), vertex_count(other.vertex_count), edge_count(other.edge_count) {
        other.vertices = nullptr;
        other.vertex_count = 0;
        other.edge_count = 0;
    }
    
    Graph& operator=(Graph&& other) noexcept {
        if (this != &other) {
            clear();
            vertices = other.vertices;
            vertex_count = other.vertex_count;
            edge_count = other.edge_count;
            
            other.vertices = nullptr;
            other.vertex_count = 0;
            other.edge_count = 0;
        }
        return *this;
    }
    
    void swap(Graph& other) noexcept {
        std::swap(vertices, other.vertices);
        std::swap(vertex_count, other.vertex_count);
        std::swap(edge_count, other.edge_count);
    }
    
    // Основные методы
    bool add_vertex(const VertexType& value) {
        if (has_vertex(value)) return false;
        
        Vertex* new_vertex = new Vertex(value);
        new_vertex->next = vertices;
        vertices = new_vertex;
        vertex_count++;
        return true;
    }
    
    bool remove_vertex(const VertexType& value) {
        Vertex* prev = nullptr;
        Vertex* current = vertices;
        
        // Находим вершину для удаления
        while (current && current->data != value) {
            prev = current;
            current = current->next;
        }
        
        if (!current) return false;
        
        // Удаляем все рёбра, ведущие к этой вершине
        Vertex* temp = vertices;
        while (temp) {
            remove_edge_if(temp->data, value);
            temp = temp->next;
        }
        
        // Удаляем все исходящие рёбра
        Edge* edge = current->edges_out;
        while (edge) {
            Edge* next_edge = edge->next;
            delete edge;
            edge = next_edge;
            edge_count--;
        }
        
        // Удаляем саму вершину
        if (prev) {
            prev->next = current->next;
        } else {
            vertices = current->next;
        }
        
        delete current;
        vertex_count--;
        return true;
    }
    
    bool add_edge(const VertexType& from, const VertexType& to, const EdgeType& weight = EdgeType()) {
        Vertex* from_vertex = find_vertex(from);
        Vertex* to_vertex = find_vertex(to);
        
        if (!from_vertex || !to_vertex) return false;
        
        // Проверяем, есть ли уже такое ребро
        Edge* edge = from_vertex->edges_out;
        while (edge) {
            if (edge->target == to_vertex) {
                edge->weight = weight;  // Обновляем вес, если ребро уже существует
                return true;
            }
            edge = edge->next;
        }
        
        // Добавляем новое ребро
        Edge* new_edge = new Edge(to_vertex, weight);
        new_edge->next = from_vertex->edges_out;
        from_vertex->edges_out = new_edge;
        edge_count++;
        return true;
    }
    
    bool remove_edge(const VertexType& from, const VertexType& to) {
        Vertex* from_vertex = find_vertex(from);
        if (!from_vertex) return false;
        
        Edge* prev = nullptr;
        Edge* current = from_vertex->edges_out;
        
        while (current) {
            Vertex* target = current->target;
            if (target->data == to) {
                if (prev) {
                    prev->next = current->next;
                } else {
                    from_vertex->edges_out = current->next;
                }
                delete current;
                edge_count--;
                return true;
            }
            prev = current;
            current = current->next;
        }
        
        return false;
    }
    
    bool has_vertex(const VertexType& value) const {
        return find_vertex(value) != nullptr;
    }
    
    bool has_edge(const VertexType& from, const VertexType& to) const {
        Vertex* from_vertex = find_vertex(from);
        if (!from_vertex) return false;
        
        Edge* edge = from_vertex->edges_out;
        while (edge) {
            if (edge->target->data == to) {
                return true;
            }
            edge = edge->next;
        }
        
        return false;
    }
    
    EdgeType get_edge_weight(const VertexType& from, const VertexType& to) const {
        Vertex* from_vertex = find_vertex(from);
        if (!from_vertex) throw std::out_of_range("Vertex not found");
        
        Edge* edge = from_vertex->edges_out;
        while (edge) {
            if (edge->target->data == to) {
                return edge->weight;
            }
            edge = edge->next;
        }
        
        throw std::out_of_range("Edge not found");
    }
    
    size_t vertex_degree(const VertexType& value) const {
        Vertex* vertex = find_vertex(value);
        if (!vertex) return 0;
        
        size_t count = 0;
        Edge* edge = vertex->edges_out;
        while (edge) {
            count++;
            edge = edge->next;
        }
        
        return count;
    }
    
    size_t in_degree(const VertexType& value) const {
        Vertex* vertex = find_vertex(value);
        if (!vertex) return 0;
        
        size_t count = 0;
        Vertex* temp = vertices;
        while (temp) {
            Edge* edge = temp->edges_out;
            while (edge) {
                if (edge->target == vertex) {
                    count++;
                }
                edge = edge->next;
            }
            temp = temp->next;
        }
        
        return count;
    }
    
    size_t out_degree(const VertexType& value) const {
        return vertex_degree(value);
    }
    
    size_t num_vertices() const {
        return vertex_count;
    }
    
    size_t num_edges() const {
        return edge_count;
    }
    
    void clear() {
        while (vertices) {
            Vertex* next_vertex = vertices->next;
            
            Edge* edge = vertices->edges_out;
            while (edge) {
                Edge* next_edge = edge->next;
                delete edge;
                edge = next_edge;
            }
            
            delete vertices;
            vertices = next_vertex;
        }
        
        vertex_count = 0;
        edge_count = 0;
    }
    
    // Итераторы
    VertexIterator begin_vertices() const {
        return VertexIterator(vertices);
    }
    
    VertexIterator end_vertices() const {
        return VertexIterator(nullptr);
    }
    
    EdgeIterator begin_edges(const VertexType& value) const {
        Vertex* vertex = find_vertex(value);
        if (!vertex) return EdgeIterator(nullptr);
        return EdgeIterator(vertex->edges_out);
    }
    
    EdgeIterator end_edges(const VertexType& value) const {
        return EdgeIterator(nullptr);
    }
    
private:
    Vertex* find_vertex(const VertexType& value) const {
        Vertex* temp = vertices;
        while (temp) {
            if (temp->data == value) {
                return temp;
            }
            temp = temp->next;
        }
        return nullptr;
    }
    
    void remove_edge_if(const VertexType& from, const VertexType& to) {
        Vertex* from_vertex = find_vertex(from);
        if (!from_vertex) return;
        
        Edge* prev = nullptr;
        Edge* current = from_vertex->edges_out;
        
        while (current) {
            Vertex* target = current->target;
            if (target->data == to) {
                if (prev) {
                    prev->next = current->next;
                } else {
                    from_vertex->edges_out = current->next;
                }
                Edge* to_delete = current;
                current = current->next;
                delete to_delete;
                edge_count--;
            } else {
                prev = current;
                current = current->next;
            }
        }
    }
};

#include <cassert>

void test_graph() {
    // Тест создания графа
    Graph<int> g;
    assert(g.num_vertices() == 0);
    assert(g.num_edges() == 0);
    
    // Тест добавления вершин
    assert(g.add_vertex(1));
    assert(g.add_vertex(2));
    assert(g.add_vertex(3));
    assert(!g.add_vertex(1));  // Дубликат
    assert(g.num_vertices() == 3);
    
    // Тест добавления рёбер
    assert(g.add_edge(1, 2));
    assert(g.add_edge(1, 3));
    assert(g.add_edge(2, 3));
    assert(!g.add_edge(1, 4));  // Несуществующая вершина
    assert(g.num_edges() == 3);
    
    // Тест проверки существования
    assert(g.has_vertex(1));
    assert(!g.has_vertex(4));
    assert(g.has_edge(1, 2));
    assert(!g.has_edge(2, 1));
    
    // Тест степени вершины
    assert(g.vertex_degree(1) == 2);
    assert(g.in_degree(3) == 2);
    assert(g.out_degree(1) == 2);
    
    // Тест удаления
    assert(g.remove_edge(1, 2));
    assert(!g.has_edge(1, 2));
    assert(g.num_edges() == 2);
    
    assert(g.remove_vertex(3));
    assert(!g.has_vertex(3));
    assert(!g.has_edge(1, 3));
    assert(!g.has_edge(2, 3));
    assert(g.num_vertices() == 2);
    assert(g.num_edges() == 0);
    
    // Тест итераторов
    g.add_vertex(4);
    g.add_edge(1, 4);
    g.add_edge(2, 4);
    
    int vertex_count = 0;
    for (auto it = g.begin_vertices(); it != g.end_vertices(); ++it) {
        vertex_count++;
    }
    assert(vertex_count == 3);
    
    int edge_count = 0;
    for (auto it = g.begin_edges(1); it != g.end_edges(1); ++it) {
        edge_count++;
    }
    assert(edge_count == 1);
    
    // Тест очистки
    g.clear();
    assert(g.num_vertices() == 0);
    assert(g.num_edges() == 0);
    
    // Тест копирования
    Graph<int> g1;
    g1.add_vertex(1);
    g1.add_vertex(2);
    g1.add_edge(1, 2);
    
    Graph<int> g2 = g1;
    assert(g2.has_vertex(1));
    assert(g2.has_vertex(2));
    assert(g2.has_edge(1, 2));
    
    // Тест перемещения
    Graph<int> g3 = std::move(g1);
    assert(g3.has_vertex(1));
    assert(g1.num_vertices() == 0);
}

int main() {
    test_graph();
    std::cout << "All tests passed!" << std::endl;
    return 0;
}
