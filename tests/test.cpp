#include <gtest/gtest.h>
#include <cstdio>
#include <fstream>
#include <sstream>
#include "../code_1/code.hpp"
using namespace std;
static NBAPlayer player(int id, string name = "Player") {
    NBAPlayer p{};
    p.id = id;
    p.name = name;
    p.team = "DEN";
    p.games = 50;
    p.points = 20;
    p.rebounds = 5;
    p.assists = 4;
    return p;
}
static void insertAll(nbaTree& tree, vector<int> ids) {
    for (int id : ids) tree.insert(player(id));
}
TEST(InsertTest, EmptyTree) { nbaTree t; EXPECT_TRUE(t.insert(player(5))); }
TEST(InsertTest, DuplicateId) { nbaTree t; t.insert(player(5)); EXPECT_FALSE(t.insert(player(5))); }
TEST(InsertTest, InvalidId) { nbaTree t; EXPECT_FALSE(t.insert(player(0))); }
TEST(InsertTest, NegativePoints) { nbaTree t; auto p=player(1); p.points=-2; EXPECT_FALSE(t.insert(p)); }
TEST(SearchTest, Root) { nbaTree t; insertAll(t,{5,3,7}); ASSERT_NE(t.search(5),nullptr); EXPECT_EQ(t.search(5)->id,5); }
TEST(SearchTest, Left) { nbaTree t; insertAll(t,{5,3,7}); ASSERT_NE(t.search(3),nullptr); EXPECT_EQ(t.search(3)->id,3); }
TEST(SearchTest, Right) { nbaTree t; insertAll(t,{5,3,7}); ASSERT_NE(t.search(7),nullptr); EXPECT_EQ(t.search(7)->id,7); }
TEST(SearchTest, Missing) { nbaTree t; insertAll(t,{5}); EXPECT_EQ(t.search(9),nullptr); }
TEST(SearchTest, Empty) { nbaTree t; EXPECT_EQ(t.search(5),nullptr); }
TEST(NextTest, FindsSuccessor) { nbaTree t; insertAll(t,{5,3,7}); ASSERT_NE(t.next(5),nullptr); EXPECT_EQ(t.next(5)->id,7); }
TEST(NextTest, NoSuccessor) { nbaTree t; insertAll(t,{5,3,7}); EXPECT_EQ(t.next(7),nullptr); }
TEST(PreviousTest, FindsPredecessor) { nbaTree t; insertAll(t,{5,3,7}); ASSERT_NE(t.previous(5),nullptr); EXPECT_EQ(t.previous(5)->id,3); }
TEST(PreviousTest, NoPredecessor) { nbaTree t; insertAll(t,{5,3,7}); EXPECT_EQ(t.previous(3),nullptr); }
TEST(TraversalTest, Ascending) { nbaTree t; insertAll(t,{5,2,8}); auto v=t.inOrder(); EXPECT_EQ(v[0]->id,2); EXPECT_EQ(v[2]->id,8); }
TEST(TraversalTest, Empty) { nbaTree t; EXPECT_TRUE(t.inOrder().empty()); }
TEST(SizeTest, CountsPlayers) { nbaTree t; insertAll(t,{5,2,8}); EXPECT_EQ(t.size(),3u); }
TEST(AverageTest, EmptyIsZero) { nbaTree t; EXPECT_DOUBLE_EQ(t.averagePoints(),0); }
TEST(AverageTest, CalculatesAverage) { nbaTree t; auto a=player(1); auto b=player(2); a.points=10; b.points=30; t.insert(a); t.insert(b); EXPECT_DOUBLE_EQ(t.averagePoints(),20); }
TEST(DisplayTest, ShowsName) { stringstream s; printPlayer(s,player(1,"Nikola Jokic")); EXPECT_NE(s.str().find("Nikola Jokic"),string::npos); }
TEST(DisplayTest, ShowsStats) { stringstream s; printDetails(s,player(1)); EXPECT_NE(s.str().find("PPG 20"),string::npos); }
TEST(SplitTest, SevenFields) { EXPECT_EQ(splitLine("1,a,b,2,3,4,5").size(),7u); }
TEST(SplitTest, TrailingEmpty) { EXPECT_EQ(splitLine("a,b,").size(),3u); }
TEST(StripTest, RemovesCR) { EXPECT_EQ(stripCR("abc\r"),"abc"); }
TEST(LoadTest, ValidRow) { nbaTree t; EXPECT_TRUE(loadLine("1,Nikola Jokic,DEN,60,26.5,12.2,9.1",t)); }
TEST(LoadTest, ShortRow) { nbaTree t; EXPECT_FALSE(loadLine("1,Nikola Jokic",t)); }
TEST(LoadTest, InvalidNumber) { nbaTree t; EXPECT_FALSE(loadLine("1,Nikola Jokic,DEN,60,abc,12.2,9.1",t)); }
TEST(LoadTest, Duplicate) { nbaTree t; loadLine("1,Nikola Jokic,DEN,60,26.5,12.2,9.1",t); EXPECT_FALSE(loadLine("1,Nikola Jokic,DEN,60,26.5,12.2,9.1",t)); }
TEST(CsvTest, MissingFile) { nbaTree t; EXPECT_EQ(loadCsv("missing_nba_test_file.csv",t),-1); }
TEST(CsvTest, SampleDatasetHasThirtySix) { nbaTree t; EXPECT_EQ(loadCsv(NBA_CSV_PATH,t),36); }
TEST(CsvTest, BadRowsSkipped) { const string path="nba_test_bad.csv"; { ofstream f(path); f<<"id,name,team,games,points,rebounds,assists\n1,A,DEN,10,2,3,4\nbad\n"; } nbaTree t; EXPECT_EQ(loadCsv(path,t),1); remove(path.c_str()); }
