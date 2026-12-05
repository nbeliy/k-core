using Printf
using EzXML, Graphs, GraphIO

function bench_load(path::String, iter::Int64)

  t = 0;
  t2 = 0;
  for i = 1:iter
    start = time();
    loadgraph(path, "G" ,GraphIO.GraphML.GraphMLFormat());
    x = time() - start;
    t += x;
    t2 += x * x;
  end
  @printf "%d iterations took %g seconds in total\n" iter t;
  t /= iter;
  var = sqrt(t2 / iter - t * t);
  @printf "\t %e +- %e seconds per iteration\n" t var;
end

function bench_core(path::String, iter::Int64)
  gr = loadgraph(path, "G" ,GraphIO.GraphML.GraphMLFormat());
  @printf "Graph loaded\n";
  t = 0;
  t2 = 0;
  for i = 1:iter
    start = time();
    core_number(gr);
    x = time() - start;
    t += x;
    t2 += x * x;
  end
  @printf "%d iterations took %g seconds in total\n" iter t;
  t /= iter;
  var = sqrt(t2 / iter - t * t);
  @printf "\t %e +- %e seconds per iteration\n" t var;

end
